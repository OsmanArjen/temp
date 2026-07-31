#pragma once
#include <vector>
namespace roj {
	template<typename T>
	class Event {
	public:
		template<typename... Args>
		void send(Args&&... args) {
			m_queue.emplace_back(std::forward<Args>(args)...);
		}
		const std::vector<T>& get() const {
			return m_queue;
		}
		void clear() {
			m_queue.clear();
		}
	private:
		std::vector<T> m_queue;
	};
}