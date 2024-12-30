/**
* @file		dl_vertex.h
* @brief	顶点
*
*
* @version	1.0
* @author	lveyou
* @date		23-07-09
*
* @note		
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include <vulkan/vulkan.h>
#include "dl_type.h"

namespace dl
{

//! 3d顶点
struct Vertex
{
	Position3 _pos;
	Position2 _uv;
	Position3 _normal;
	Position3 _tangent;
	static VkVertexInputBindingDescription getBindingDescription()
	{
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(Vertex);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return bindingDescription;
	}
	static std::array<VkVertexInputAttributeDescription, 4> getAttributeDescriptions()
	{
		std::array<VkVertexInputAttributeDescription, 4> attributeDescriptions{};
		uint32_t i = 0;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(Vertex, _pos);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(Vertex, _uv);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(Vertex, _normal);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(Vertex, _tangent);
		return attributeDescriptions;
	}
};

constexpr size_t NUM_BONE = 4;
//! 3d顶点（带骨骼）
struct VertexBone
{
	Position3 _pos;
	Position2 _uv0;
	Position2 _uv1;
	Position3 _normal;
	Position3 _tangent;
	Position4 _weight0;
	std::array<uint32_t, NUM_BONE> _joint0;
	Position4 _color;
	static VkVertexInputBindingDescription getBindingDescription()
	{
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(VertexBone);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return bindingDescription;
	}
	static std::array<VkVertexInputAttributeDescription, 8> getAttributeDescriptions()
	{
		std::array<VkVertexInputAttributeDescription, 8> attributeDescriptions{};
		uint32_t i = 0;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _pos);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _uv0);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _uv1);
		++i;				  
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _normal);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _tangent);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32A32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _weight0);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32A32_UINT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _joint0);
		++i;
		attributeDescriptions[i].binding = 0;
		attributeDescriptions[i].location = i;
		attributeDescriptions[i].format = VK_FORMAT_R32G32B32A32_SFLOAT;
		attributeDescriptions[i].offset = offsetof(VertexBone, _color);

		return attributeDescriptions;
	}
};

//! 材质
struct Material
{
	Position4 _diffuseAlbedo;//漫反射率
	Position3 _fresnelR0;	//菲涅耳系数
	float _roughness;		//粗糙度

	bool operator==(const Material& b) const
	{
		return _roughness == b._roughness
			&& _fresnelR0 == b._fresnelR0
			&& _diffuseAlbedo == b._diffuseAlbedo;
	}
};


//! 2d顶点
struct Vertex2D
{
	Position3 _pos;
	Color _color;
	Position2 _uv;
	static VkVertexInputBindingDescription getBindingDescription()
	{
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(Vertex2D);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return bindingDescription;
	}
	static std::array<VkVertexInputAttributeDescription, 3> getAttributeDescriptions()
	{
		std::array<VkVertexInputAttributeDescription, 3> attributeDescriptions{};
		attributeDescriptions[0].binding = 0;
		attributeDescriptions[0].location = 0;
		attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(Vertex2D, _pos);
		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
		attributeDescriptions[1].offset = offsetof(Vertex2D, _color);
		attributeDescriptions[2].binding = 0;
		attributeDescriptions[2].location = 2;
		attributeDescriptions[2].format = VK_FORMAT_R32G32_SFLOAT;
		attributeDescriptions[2].offset = offsetof(Vertex2D, _uv);
		return attributeDescriptions;
	}
};

//! 顶点
struct VertexGfx
{
	Position3 _pos;
	Color _color;
	static VkVertexInputBindingDescription getBindingDescription()
	{
		VkVertexInputBindingDescription bindingDescription{};
		bindingDescription.binding = 0;
		bindingDescription.stride = sizeof(VertexGfx);
		bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
		return bindingDescription;
	}
	static std::array<VkVertexInputAttributeDescription, 2> getAttributeDescriptions()
	{
		std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions{};
		attributeDescriptions[0].binding = 0;
		attributeDescriptions[0].location = 0;
		attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
		attributeDescriptions[0].offset = offsetof(VertexGfx, _pos);
		attributeDescriptions[1].binding = 0;
		attributeDescriptions[1].location = 1;
		attributeDescriptions[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
		attributeDescriptions[1].offset = offsetof(VertexGfx, _color);
		return attributeDescriptions;
	}
};

}

#endif