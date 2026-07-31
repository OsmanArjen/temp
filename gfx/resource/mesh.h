#pragma once
#include <vector>

namespace roj {	
	enum class GfxVertexFormat { 
		Uint8, 
		Uint10, 
		Int16, 
		Half, 
		Float 
	};

	enum class GfxVertexSemantic {
		Position,  
		Normal,    
		Tangent,   
		Bitangent, 
		Color0,    
		Color1,    
		Color2,    
		Color3,    
		Indices,   
		Weight,    
		TexCoord0, 
		TexCoord1, 
		TexCoord2, 
		TexCoord3, 
		TexCoord4, 
		TexCoord5, 
		TexCoord6, 
		TexCoord7, 
	};

	struct GfxVertexAttribute {
		GfxVertexSemantic type;
		GfxVertexFormat format;
		uint8_t component;
		bool normalized;
	};

	struct GfxMeshData {
		std::vector<GfxVertexAttribute> layout;
		std::vector<std::byte> vertices;
		std::vector<uint32_t> indices;

		static void on_construct(entt::registry&, entt::entity);
		static void on_update(entt::registry&, entt::entity);
		static void on_destroy(entt::registry&, entt::entity);
	};

	struct GfxMeshHandle {
		uint16_t vbh{ UINT16_MAX };
		uint16_t ibh{ UINT16_MAX };
	};
}