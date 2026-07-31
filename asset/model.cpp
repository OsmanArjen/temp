#include "model.h"
#include "../gfx/resource/mesh.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "entt/entity/registry.hpp"

namespace {
    uint16_t getChildrenCount(aiNode* node) {
        uint16_t count = node->mNumChildren;
        for (size_t i = 0; i < node->mNumChildren; i++) {
            count += getChildrenCount(node->mChildren[i]);
        }
        return count;
    }

    glm::mat4 aiMat4ToGlm(const aiMatrix4x4& from) {
        glm::mat4 to;
        to[0][0] = from.a1; to[1][0] = from.a2; to[2][0] = from.a3; to[3][0] = from.a4;
        to[0][1] = from.b1; to[1][1] = from.b2; to[2][1] = from.b3; to[3][1] = from.b4;
        to[0][2] = from.c1; to[1][2] = from.c2; to[2][2] = from.c3; to[3][2] = from.c4;
        to[0][3] = from.d1; to[1][3] = from.d2; to[2][3] = from.d3; to[3][3] = from.d4;
        return to;
    }
    roj::GfxMeshData processMesh(aiMesh* aimesh) {
        aimesh.
    }
    void processNode(aiNode* ainode, roj::ModelNode* parent, 
        std::vector<roj::ModelNode>& nodes, uint32_t& currIdx) {
        roj::ModelNode& node = nodes[currIdx];

        node.index = currIdx;
        node.name = ainode->mName.C_Str();
        node.local = aiMat4ToGlm(ainode->mTransformation);
        node.parent = parent;
        node.mesh = entt::null;

        node.children.reserve(ainode->mNumChildren);

        roj::ModelNode* currNode = &node;

        for (unsigned int i = 0; i < ainode->mNumChildren; i++) {
            currIdx++;
            node.children.push_back(&nodes[currIdx]);
            processNode(ainode->mChildren[i], currNode, nodes, currIdx);
        }
    }
}

namespace roj {
    void ModelScene::on_construct(entt::registry& reg, entt::entity ent) {
        ModelScene& model = reg.get<ModelScene>(ent);

        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(
            model.path,
            aiProcess_Triangulate |
            aiProcess_GenSmoothNormals |
            aiProcess_FlipUVs |
            aiProcess_CalcTangentSpace
        );

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            model.log += importer.GetErrorString();
            model.root = nullptr;
            return;
        }

        model.nodes.resize(getChildrenCount(scene->mRootNode) + 1);
        model.root = &model.nodes[0];

        uint32_t currIdx = 0;
        processNode(scene->mRootNode, nullptr, model.nodes, currIdx);
    }
}