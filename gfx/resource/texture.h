#pragma once
#include <vector>
#include <string>
#include "entt/entity/fwd.hpp"

namespace roj {

	enum class GfxTextureFormat
	{
		BC1, BC2, BC3, BC4, BC5, BC6H, BC7,
		ETC1, ETC2, ETC2A, ETC2A1,
		PTC12, PTC14, PTC12A, PTC14A, PTC22, PTC24,
		ATC, ATCE, ATCI,
		ASTC4x4, ASTC5x4, ASTC5x5, ASTC6x5, ASTC6x6,
		ASTC8x5, ASTC8x6, ASTC8x8, ASTC10x5, ASTC10x6,
		ASTC10x8, ASTC10x10, ASTC12x10, ASTC12x12,

		Unknown,  // Unknown compressed format

		R1, A8, R8, R8I, R8U, R8S,
		R16, R16I, R16U, R16F, R16S,
		R32I, R32U, R32F,
		RG8, RG8I, RG8U, RG8S,
		RG16, RG16I, RG16U, RG16F, RG16S,
		RG32I, RG32U, RG32F,
		RGB8, RGB8I, RGB8U, RGB8S, RGB9E5F,
		BGRA8, RGBA8, RGBA8I, RGBA8U, RGBA8S,
		RGBA16, RGBA16I, RGBA16U, RGBA16F, RGBA16S,
		RGBA32I, RGBA32U, RGBA32F,
		B5G6R5, R5G6B5, BGRA4, RGBA4, BGR5A1, RGB5A1,
		RGB10A2, RG11B10F,

		UnknownDepth,

		D16, D24, D24S8, D32, D16F, D24F, D32F, D0S8
	};

	enum class GfxTextureDimension { TexD2, TexD3, TexCube };

	struct GfxTextureData {
		GfxTextureFormat format;
		GfxTextureDimension dimension;
		uint32_t mipLevel;
		uint16_t width,height;
		uint16_t depth,layers;
		std::vector<std::byte> texels;

		static void on_construct(entt::registry&, entt::entity);
		static void on_update(entt::registry&, entt::entity);
		static void on_destroy(entt::registry&, entt::entity);
		
	};
}