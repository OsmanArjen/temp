#include "mesh.h"
#include "texture.h"
#include "bgfx/bgfx.h"
#include "entt/entity/registry.hpp"

namespace roj {
void GfxTextureData::on_construct(entt::registry& reg, entt::entity id) {
    auto& data = reg.get<roj::GfxTextureData>(id);
    auto fmt = static_cast<bgfx::TextureFormat::Enum>(data.format);

    const bgfx::Memory* mem =
        bgfx::makeRef(data.texels.data(), uint32_t(data.texels.size()));

    bgfx::TextureHandle handle = BGFX_INVALID_HANDLE;
    switch (data.dimension)
    {
    case roj::GfxTextureDimension::TexD2:
        handle = bgfx::createTexture2D(
            data.width, data.height,
            data.mipLevel > 1, data.layers,
            fmt, BGFX_TEXTURE_NONE, mem);
        break;
    case roj::GfxTextureDimension::TexD3:
        handle = bgfx::createTexture3D(data.width, data.height,
            data.depth, data.mipLevel > 1,
            fmt, BGFX_TEXTURE_NONE, mem);
        break;
    case roj::GfxTextureDimension::TexCube:
        handle = bgfx::createTextureCube(data.width, data.mipLevel > 1,
            data.layers, fmt, BGFX_TEXTURE_NONE, mem);
        break;
    }

    reg.emplace_or_replace<bgfx::TextureHandle>(id, handle);
}

void GfxMeshData::on_construct(entt::registry& reg, entt::entity id) {
    auto& data = reg.get<roj::GfxMeshData>(id);
    bgfx::VertexLayout layout;
    layout.begin();
    for (auto&& attr : data.layout) {
        layout.add(static_cast<bgfx::Attrib::Enum>(attr.type), attr.component,
            static_cast<bgfx::AttribType::Enum>(attr.format), attr.normalized);
    }
    layout.end();

    const bgfx::Memory* vmem = bgfx::makeRef(data.vertices.data(), uint32_t(data.vertices.size()));
    const bgfx::Memory* imem = bgfx::makeRef(data.indices.data(),
        uint32_t(data.indices.size() * sizeof(uint32_t)));

    auto vbh = bgfx::createVertexBuffer(vmem, layout);
    auto ibh = bgfx::createIndexBuffer(imem, BGFX_BUFFER_INDEX32);
    reg.emplace_or_replace<roj::GfxMeshHandle>(id, vbh.idx, ibh.idx);
}

void GfxTextureData::on_update(entt::registry& reg, entt::entity id) {
    GfxTextureData::on_destroy(reg, id);
    GfxTextureData::on_construct(reg, id);
}

void GfxMeshData::on_update(entt::registry& reg, entt::entity id) {
    GfxMeshData::on_destroy(reg, id);
    GfxMeshData::on_construct(reg, id);
}

void GfxTextureData::on_destroy(entt::registry& reg, entt::entity id) {
    auto handle = reg.get<bgfx::TextureHandle>(id);
    bgfx::destroy(handle);
}
void GfxMeshData::on_destroy(entt::registry& reg, entt::entity id) {
    auto handle = reg.get<GfxMeshHandle>(id);
    bgfx::destroy(bgfx::VertexBufferHandle{ handle.vbh });
    bgfx::destroy(bgfx::IndexBufferHandle{ handle.ibh });
}

}