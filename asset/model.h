#pragma once
#include <string>
#include <vector>
#include "glm/mat4x4.hpp"
#include "entt/entity/fwd.hpp"
namespace roj {
    struct ModelNode {
        uint32_t index;
        std::string name;
        glm::mat4 local;

        ModelNode* parent = nullptr;
        std::vector<ModelNode*> children;
        entt::entity mesh;
    };

    struct ModelScene {
        static void on_construct(entt::registry&, entt::entity);
        std::string path;
        std::string log;
        ModelNode* root;
        std::vector<ModelNode> nodes;
    };
}
