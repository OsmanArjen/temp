#pragma once
#include "core/system.h"
#include "taskflow/taskflow.hpp"
#include "entt/entt.hpp"


namespace roj
{

	class Root {
	public:
		entt::registry& world() {
			return m_registry;
		}

		template<typename TCtx, typename... Args>
		TCtx& context(Args&&... args) {
			return m_registry.ctx().emplace<TCtx>(std::forward<Args>(args)...);
		}

		template<auto VFlow, auto Fn> 
		auto system() {
			size_t idx = flow(roj::tag<VFlow>::value());
			return SystemEntry<Fn>(m_graphs[idx]);
		}

		template<auto VFlow>
		auto preflow(){
			size_t idx = flow(roj::tag<VFlow>::value());
			return entt::sink{ m_preflows[idx] };
		}

		template<auto VFlow>
		auto postflow()  {
			size_t idx = flow(roj::tag<VFlow>::value());
			return entt::sink{ m_postflows[idx] };
		}

		void build() {
			for (size_t idx = 0; idx < m_graphs.size(); ++idx) {
				auto& taskflow = m_taskflows[idx];
				const auto matrix = m_graphs[idx].build();
				const auto& callbacks = m_graphs[idx].vertices();

				std::vector<tf::Task> tasks;
				tasks.reserve(callbacks.size());
				taskflow.clear();
				for (std::size_t v : matrix.vertices()) {
					if (callbacks[v]) {
						tasks.emplace_back(
							taskflow.emplace([systemfn = callbacks[v], &registry = m_registry]() {
								systemfn(registry);
								})
						);
					}
					else {
						tasks.emplace_back(taskflow.placeholder());
					}
				}

				for (auto [pred, succ] : matrix.edges()) {
					tasks[pred].precede(tasks[succ]);
				}
			}
		}

		template<auto VEntryFlow>
		void launch() {
			size_t idx = flow(roj::tag<VEntryFlow>::value());
			m_preflows[idx].publish(m_registry);
			m_executor.run(m_taskflows[idx]).wait();
			m_postflows[idx].publish(m_registry);
		}
	private:
		size_t flow(entt::id_type tag) {
			auto [it, inserted] = m_tags.emplace(tag);
			if (inserted) {
				m_graphs.emplace_back();
				m_taskflows.emplace_back();
				m_preflows.emplace_back();
				m_postflows.emplace_back();
			}
			return static_cast<size_t>(it - m_tags.begin());
		}
	private:
		using hook_sigh_t = entt::sigh<void(entt::registry&)>;
		entt::dense_set<entt::id_type, std::identity> m_tags;
		std::vector<SystemGraph> m_graphs;
		std::vector<tf::Taskflow> m_taskflows;
		std::vector<hook_sigh_t> m_preflows;
		std::vector<hook_sigh_t> m_postflows;
		entt::registry m_registry;
		tf::Executor m_executor;
	};
}