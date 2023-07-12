/**
* @file		dl_model.h
* @brief	模型类
*
*
* @version	1.0
* @author	lveyou
* @date		22-08-17
*
* @info		拥有顶点缓冲、索引缓冲可绘制实例
* @info		间接引用材质（包含贴图）
*/
#pragma once
#include <vulkan/vulkan.h>

#include "dl_model_common.h"
#include "dl_model_bone.h"


namespace dl
{

class Model
{
	friend class VK;
	friend class Actor;//添加实例
	friend class FactoryImp;//获得蒙皮
private:
	//绘制实例
	struct Node
	{
		size_t _idPerObject;//push_constent使用（自己矩阵）
		size_t _idBone;//ubBone使用
	};
	

	VkBuffer _vertexBuffer;							//顶点缓冲
	VkDeviceMemory _vertexBufferMemory;				//顶点缓冲内存
	VkBuffer _indexBuffer;							//索引缓冲
	VkDeviceMemory _indexBufferMemory;				//索引缓冲内存
	std::vector<ModelSub> _allSub;		//子模型数据
	std::vector<Node> _mulNode; //实例矩阵（每个actor有一个）
	
	BoneData* _boneData;//骨骼数据
};

}