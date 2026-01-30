/**
* @file		dl_vk.h
* @brief	vulkan相关
*
*
* @version	1.0
* @author	lveyou
* @date		23-06-24
*
* @note
*/
#pragma once

#ifndef DL_DISABLE_RENDER
#include <optional>
#include <vector>
#include <unordered_map>

#include "system/dl_platform.h"

#if (DL_PLATFORM != DL_PLATFORM_ANDROID)
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#else
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_android.h>
#include "system/dl_android.h"
#endif

#include "io/dl_log.h"
#include "math/dl_matrix.h"
#include "render/dl_sprite.h"
#include "base/dl_type_user.h"
#include "memory/dl_buffer.h"
#include "vk/dl_vertex.h"
#include "render/dl_image.h"
#include "render/dl_model.h"
#include "base/dl_color.h"
#include "render/dl_model_object.h"
#include "render/dl_camera.h"
#include "render/dl_render_def.h"

namespace dl
{

//队列族
struct QueueFamilyIndices
{
	std::optional<uint32_t> _graphicsFamily;
	std::optional<uint32_t> _presentFamily;
	bool IsComplete()
	{
		return _graphicsFamily.has_value() && _presentFamily.has_value();
	}
};

//交换链支持细节
struct SwapChainSupportDetails
{
	VkSurfaceCapabilitiesKHR _capabilities;
	std::vector<VkSurfaceFormatKHR> _formats;
	std::vector<VkPresentModeKHR> _presentModes;
};

//
struct Texture
{
	VkImage _textureImage;							//纹理图像
	VkDeviceMemory _textureImageMemory;				//纹理图像内存
	VkImageView _textureImageView;					//纹理图像视图
	uint32_t _mipLevel;								//mipmap数（和图像大小有关）
	uint32_t _width;//宽，仅2d管线的纹理填充
	uint32_t _height;//高，仅2d管线的纹理填充
	void Delete(VkDevice device)
	{
		vkDestroyImageView(device, _textureImageView, nullptr);
		vkDestroyImage(device, _textureImage, nullptr);
		vkFreeMemory(device, _textureImageMemory, nullptr);
	}
};


// frame数量
constexpr size_t NUM_MAX_FRAME_IN_FLIGHT = 2;
// 最大图元数
constexpr size_t NUM_MAX_PRIMITIVE = 1024;
// 最大描述符数量，应该是最大图元数 * frame * 2
constexpr size_t NUM_MAX_DESCRIPTOR_POOL = NUM_MAX_FRAME_IN_FLIGHT * NUM_MAX_PRIMITIVE * 2;
// 最大材质数（ubMaterial）
constexpr size_t NUM_MAX_MATERIAL = 50;
// 最大骨骼实例（ubBone）
constexpr size_t NUM_MAX_BONE = 128;
// 单个实例最大骨骼数（ubBone[96]）与shader一致
constexpr size_t NUM_MAX_JOINT = 256;

// 最大drawcall数（2d）
constexpr size_t NUM_MAX_DRAW_CALL_2D = 100;
// 最大精灵数
constexpr size_t NUM_MAX_2D_SPRITE = 402400;
// 单个drawcall索引数（2d）
constexpr size_t NUM_2D_INDEX = 6 * NUM_MAX_2D_SPRITE;
// 最大描述符数量，应该是dc * frame
constexpr size_t NUM_MAX_DESCRIPTOR_POOL_2D = NUM_MAX_FRAME_IN_FLIGHT * NUM_MAX_DRAW_CALL_2D;
// 初始Canvas顶点数
constexpr size_t NUM_START_2D_VERTEX = 4 * 1024;
// 最大根坐标系数（2d的cbo数）
constexpr size_t NUM_MAX_ROOT_COOR = 32;

// 样本着色
constexpr bool OPEN_SAMPLE_SHADING = false;
// 线框模式（很多设备不支持）
constexpr bool OPEN_FILL_MODE_NON_SOLID = false;

// 验证层
#ifdef NDEBUG
constexpr bool ENABLE_VALIDATION_LAYERS = false;
#else
// linux开启验证层有问题
#if (DL_PLATFORM == DL_PLATFORM_WIN32)
constexpr bool ENABLE_VALIDATION_LAYERS = true;// obs注入时有问题
#else
constexpr bool ENABLE_VALIDATION_LAYERS = false;
#endif

#endif

// 最大演员实例数量
constexpr size_t NUM_MAX_ACTOR = 10240;

// gfx顶点数
constexpr std::size_t NUM_GFX_VERTEX = 1024;
// gfx数量（点、线、三角形、2d点、2d线、2d三角形）透明再x2
constexpr std::size_t NUM_GFX = 12;
constexpr std::size_t NUM_GFX_HALF = NUM_GFX / 2;
constexpr std::size_t NUM_GFX_QUAD = NUM_GFX / 4;

// 持久映射2d ubo（效率似乎差不多）
constexpr bool USE_MAPPED_2D_UBO = false;

//! vulkan底层
class VK
{
public:
	//alignas(16) 
	struct UniformBufferObject
	{
		Matrix4 _viewProj;
	};
	struct PushConstantData
	{
		Matrix4 _model;
		Color _color;
	};
	//! 骨骼
	struct UboBone
	{
		Matrix4 _trans[NUM_MAX_JOINT];
	};

	//图元，单次draw call，多个实例共享的
	//（变换和骨骼动画是实例化的，不放这里）
	struct Primitive
	{
		size_t _idMaterial;
		size_t _idTexDiffuse;
		size_t _idTexNormal;
	};

	struct Canvas
	{
		Texture _texture;
		VkBuffer _vertexBuffer[NUM_MAX_FRAME_IN_FLIGHT];			//顶点缓冲（每帧改变）
		VkDeviceMemory _vertexBufferMemory[NUM_MAX_FRAME_IN_FLIGHT];//顶点缓冲内存
		VkDeviceSize _vertexBufferSize[NUM_MAX_FRAME_IN_FLIGHT];	//顶点缓冲大小

		std::vector<Sprite*> _allSprite;
		std::vector<Sprite*> _allSpriteTrans;

		size_t _id;
		size_t _numVertex[NUM_MAX_FRAME_IN_FLIGHT];

		void Delete(VkDevice device)
		{
			_texture.Delete(device);
			for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; ++i)
			{
				vkDestroyBuffer(device, _vertexBuffer[i], nullptr);
				vkFreeMemory(device, _vertexBufferMemory[i], nullptr);
			}
		}
	};

	using Viewport = Array<float, 4>;
	// 2dDrawCall 按 以下优先级排序拆分（每一项都不同产生拆分，所以跨Canvas必然产生拆分）
	// 1.半透明最后（放入单独的list处理）
	// 2.Canvas（顶点 + 纹理）
	// 3.矩阵
	// 4.视口
	// 5.裁剪
	// 6.采样器
	// 7.混合
	struct DrawCall
	{
		Canvas* _canvas;
		Coor* _rootCoor;
		Viewport* _viewport;
		Rect* _scissorRect;
		unsigned _sampler;
		unsigned _blend;

		// 现修改为顶点位置
		size_t _beg;
		size_t _end;

		bool operator==(const DrawCall& b) const
		{
			return _canvas == b._canvas
				&& _rootCoor == b._rootCoor
				&& _viewport == b._viewport
				&& _scissorRect == b._scissorRect
				&& _sampler == b._sampler
				&& _blend == b._blend;
		}
	};
	// dc和它拥有的sprite
	struct DrawCallList
	{
		DrawCall _dc;
		std::vector<Sprite*> _listSpr;
		bool operator==(const DrawCallList& b)
		{
			return _dc == b._dc;
		}
	};
	// 按z排序
	struct DrawCallZ
	{
		float _z;
		DrawCallList _dcl;
		bool operator==(const DrawCallZ& b)
		{
			return _z == b._z
				&& _dcl == b._dcl;
		}
	};

	struct VK2D
	{
		struct UBO
		{
			alignas(16) Matrix4 _viewProj;
		};

		// 暂未使用真正的常量缓冲，而是乘上_viewProj写入到UBO
		struct CBO
		{
			alignas(16) Matrix4 _model;
		};


		VkPipelineLayout _pipelineLayout;				//	管线布局
		VkPipeline _graphicsPipeline;					//	图形管线（无半透明）
		VkPipeline _graphicsPipelineTrans;				//	图形管线（alpha混合）
		VkPipeline _graphicsPipelineEffect;				//	图形管线（特效混合）
		VkPipeline _graphicsPipelineGray;				//	图形管线（灰度绘制）
		VkDescriptorSetLayout _descriptorSetLayout;		//	描述符集合布局
		std::vector<VkBuffer> _uniformBuffers;				// 统一缓冲
		std::vector<VkDeviceMemory> _uniformBuffersMemory;	// 统一缓冲内存
		std::vector<void*> _uniformBuffersMapped;	// 统一缓冲映射
		VkDescriptorPool _descriptorPool;				// 描述符池
		std::vector<VkDescriptorSet> _descriptorSets;	// 所有描述符集
		VkBuffer _indexBuffer;							// 索引缓冲（注意是32位）
		VkDeviceMemory _indexBufferMemory;				// 索引缓冲内存
		VkSampler _textureSampler;						// 纹理采样器
		std::array<CBO, NUM_MAX_ROOT_COOR> _allCBO;		// 常量缓冲
		size_t _curPushConstant;						// 当前使用 常量缓冲 下标
		std::array<Coor*, NUM_MAX_ROOT_COOR> _allRootCoor;	// 所有根坐标系
		Matrix4 _mat2D;									// 2d世界坐标系
		std::vector<Canvas*> _allCanvas;				// 所有画布
		RenderInfo2D _renderInfo;						// 绘制信息
	};

	struct VertexBuffer
	{
		struct Frame
		{
			VkBuffer _vertexBuffer;						// 顶点缓冲（每帧改变）
			VkDeviceMemory _vertexBufferMemory;			// 顶点缓冲内存
			VkDeviceSize _vertexBufferSize;				// 顶点缓冲大小

			VertexGfx* _vertex;
			std::size_t _index;
			std::size_t _num;

			void Lock(VkDevice device)
			{
				vkMapMemory(device, _vertexBufferMemory, 0, _vertexBufferSize, 0, (void**)&_vertex);
			}
			void Unlock(VkDevice device)
			{
				vkUnmapMemory(device, _vertexBufferMemory);
			}
			void Delete(VkDevice device)
			{
				vkDestroyBuffer(device, _vertexBuffer, nullptr);
				vkFreeMemory(device, _vertexBufferMemory, nullptr);
			}
			void PushDot(const VertexGfx& p)
			{
				_vertex[_index++] = p;
			}
		}_frame[NUM_MAX_FRAME_IN_FLIGHT];
		
		Frame& operator[](size_t i)
		{
			return _frame[i];
		}


		void Lock(VkDevice device)
		{
			for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; ++i)
			{
				_frame[i].Lock(device);
			}
		}
		void Unlock(VkDevice device)
		{
			for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; ++i)
			{
				_frame[i].Unlock(device);
			}
		}
		void Delete(VkDevice device)
		{
			for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; ++i)
			{
				_frame[i].Delete(device);
			}
		}
	};

	struct VKGfx
	{
		struct UBO
		{
			alignas(16) Matrix4 _viewProj;
		};
		VkPipelineLayout _pipelineLayout;				//管线布局
		// 3d和2d共用管线，但透明度需要区分
		std::array<VkPipeline, NUM_GFX_HALF> _vecGraphicsPipeline;// 图形管线
		VkDescriptorSetLayout _descriptorSetLayout;		//描述符集合布局
		std::vector<VkBuffer> _uniformBuffers;				//统一缓冲
		std::vector<VkDeviceMemory> _uniformBuffersMemory;	//统一缓冲内存
		VkDescriptorPool _descriptorPool;				//描述符池
		std::vector<VkDescriptorSet> _descriptorSets;	//所有描述符集

		// 点、线、三角形、2d点、2d线、2d三角形（半透明x2)
		std::array<VertexBuffer, NUM_GFX> _arrVB;
	};

	VK(GLFWwindow* window) :
		_currentFrame{ 0 },
		_bFrameBufferResize{ false }
	{
		_allValidationLayer =
		{
			"VK_LAYER_KHRONOS_validation"
		};
		_allDeviceExtension =
		{
			VK_KHR_SWAPCHAIN_EXTENSION_NAME
		};
		_init(window);
	}

	/**
	* @brief 创建shader模块
	*/
	VkShaderModule CreateShaderModule(Buffer& buf);

	/**
	* @brief 一帧逻辑（无需等待上帧完成的操作）
	*/
	void Update(std::vector<DrawCall>& list_dc, std::vector<DrawCall>& list_dc_translucent);

	/**
	* @brief 绘制一帧
	*/
	void Render(GLFWwindow* window,
		const std::vector<DrawCall>& list_dc, const std::vector<DrawCall>& list_dc_translucent);

	/**
	* @brief 设置帧缓冲大小发生变化
	*/
	void SetFrameBufferResize() { _bFrameBufferResize = true; }

	//! 调试回调函数
	static VKAPI_ATTR VkBool32 VKAPI_CALL CallbackDebug(
		VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
		VkDebugUtilsMessageTypeFlagsEXT messageType,
		const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
		void* pUserData)
	{
		if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
			log_test0(pCallbackData->pMessage);
		else if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
			log_info0(pCallbackData->pMessage);

		return VK_FALSE;
	}
	//! 验证层代理函数
	static VkResult CreateDebugUtilsMessengerEXT(VkInstance instance,
		const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
		const VkAllocationCallbacks* pAllocator,
		VkDebugUtilsMessengerEXT* pDebugMessenger)
	{
		auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
		if (func != nullptr)
			return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
		else
			return VK_ERROR_EXTENSION_NOT_PRESENT;
	}
	//! 验证层代理函数
	static void DestroyDebugUtilsMessengerEXT(VkInstance instance,
		VkDebugUtilsMessengerEXT debugMessenger,
		const VkAllocationCallbacks* pAllocator)
	{
		auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
		if (func != nullptr)
			func(instance, debugMessenger, pAllocator);
	}
	//! 填充调试信使结构
	void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
	/**
	* @brief 查找内存类型
	*/
	uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
	/**
	* @brief 创建缓冲区
	*/
	bool CreateBuffer(VkDeviceSize size,
		VkBufferUsageFlags usage, VkMemoryPropertyFlags properties,
		VkBuffer& buffer, VkDeviceMemory& bufferMemory);
	/**
	* @brief 复制缓冲区
	*/
	void CopyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
	/**
	* @brief 复制缓冲区 到 图像
	*/
	void CopyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);
	/**
	* @brief 复制缓冲区 到 图像（mipmap）
	*/
	void CopyBufferToImageMulti(
		const std::array<VkBuffer, NUM_MIPMAP_2D>& vec_buffer,
		VkImage image, const std::array<Size, NUM_MIPMAP_2D>& vec_size);
	
	/**
	* @brief 创建顶点缓冲（CPU不可访问，用于模型）
	*/
	template <typename T>
	void CreateVertexBufferGPU(const std::vector<T>& vertices,
		VkBuffer& vertexBuffer,
		VkDeviceMemory& vertexBufferMemory)
	{
		VkDeviceSize bufferSize = sizeof(T) * vertices.size();

		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		CreateBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
			stagingBuffer, stagingBufferMemory);

		void* data;
		vkMapMemory(_device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, vertices.data(), (size_t)bufferSize);
		vkUnmapMemory(_device, stagingBufferMemory);

		CreateBuffer(bufferSize,
			VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
			VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
			vertexBuffer, vertexBufferMemory);

		CopyBuffer(stagingBuffer, vertexBuffer, bufferSize);

		vkDestroyBuffer(_device, stagingBuffer, nullptr);
		vkFreeMemory(_device, stagingBufferMemory, nullptr);
	}
	/**
	* @brief 创建顶点缓冲（CPU可访问，用于2d管线）
	*/
	template <typename T>
	bool CreateVertexBufferCPU(size_t vertex_num,
		VkBuffer& vertexBuffer, VkDeviceMemory& vertexBufferMemory, VkDeviceSize& bufferSize)
	{
		bufferSize = sizeof(T) * vertex_num;
		return CreateBuffer(bufferSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
			vertexBuffer, vertexBufferMemory);

		//映射内存
		/*void* data;
		vkMapMemory(_device, vertexBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, vertices.data(), (size_t)bufferSize);
		vkUnmapMemory(_device, vertexBufferMemory);*/
	}

	/**
	* @brief 创建索引缓冲（CPU不可访问）
	* @note 索引可以使用32位也可以用16位
	* @note 小于65535个顶点，使用16位
	*/
	template<typename T>
	void CreateIndexBuffer(const std::vector<T>& indices, VkBuffer& indexBuffer, VkDeviceMemory& indexBufferMemory)
	{
		VkDeviceSize bufferSize = sizeof(T) * indices.size();

		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		CreateBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
			stagingBuffer, stagingBufferMemory);

		void* data;
		vkMapMemory(_device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, indices.data(), (size_t)bufferSize);
		vkUnmapMemory(_device, stagingBufferMemory);

		CreateBuffer(bufferSize,
			VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
			VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
			indexBuffer, indexBufferMemory);

		CopyBuffer(stagingBuffer, indexBuffer, bufferSize);

		vkDestroyBuffer(_device, stagingBuffer, nullptr);
		vkFreeMemory(_device, stagingBufferMemory, nullptr);
	}
	/**
	* @brief 创建图像
	*/
	void CreateImage(uint32_t w, uint32_t h, uint32_t mip_level, VkSampleCountFlagBits numSamples,
		VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties,
		VkImage& image, VkDeviceMemory& imageMemory);

	/**
	* @brief 创建图像视图
	*/
	VkImageView CreateImageView(VkImage image, VkFormat format,
		VkImageAspectFlags aspectFlags, uint32_t mip_level);

	/**
	* @brief 开始命令记录
	*/
	VkCommandBuffer BeginSingleTimeCommands();
	/**
	* @brief 结束命令记录
	*/
	void EndSingleTimeCommands(VkCommandBuffer commandBuffer);
	/**
	* @brief 转换图像布局
	*/
	void TransitionImageLayout(VkImage image, VkFormat format,
		VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mip_level);
	/**
	* @brief 查找支持的格式
	*/
	VkFormat FindSupportedFormat(const std::vector<VkFormat>& candidates,
		VkImageTiling tiling, VkFormatFeatureFlags features);

	//! 查找支持的深度测试
	VkFormat FindDepthFormat();
	//! 格式含有模板通道
	bool HasStencilComponent(VkFormat format)
	{
		return format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT;
	}

	VkDevice GetDevice() { return _device; }

	//! 创建一个材质（检查重复）
	size_t CreateMaterial(Material& m)
	{
		for (size_t i = 0; i < _allMaterial.size(); ++i)
		{
			if (_allMaterial[i] == m)
				return i;
		}
		size_t id = _allMaterial.size();
		void* data;
		vkMapMemory(_device, _ubMaterialMemory[id], 0, sizeof(m), 0, &data);
		memcpy(data, &m, sizeof(m));
		vkUnmapMemory(_device, _ubMaterialMemory[id]);

		_allMaterial.push_back(m);
		return id;
	}

	//! 创建一个图元（材质）
	size_t CreatePrimitive(ModelObjectMaterial& m);


	//! 创建模型 ModelObject -> Model
	Model* CreateModel(ModelObject* object);
	//! 绘制模型
	void RenderModel(VkCommandBuffer command_buffer, Model* model);
	//! 删除模型
	void DeleteModel(Model* model)
	{
		vkDestroyBuffer(_device, model->_indexBuffer, nullptr);
		vkFreeMemory(_device, model->_indexBufferMemory, nullptr);

		vkDestroyBuffer(_device, model->_vertexBuffer, nullptr);
		vkFreeMemory(_device, model->_vertexBufferMemory, nullptr);

		delete model->_modelData;
		delete model;
	}
	//! 返回 下一个可用推送常量
	size_t GetPushConstantNext()
	{
		return _curPushConstant++;
	}
	//! 返回 推送常量
	PushConstantData* GetPushConstant(size_t id)
	{
		if (id >= _allPushConstant.size())
		{
			log(fmt::format("超过 推送常量区上限：{}", _allPushConstant.size()));
			return nullptr;
		}
		return &_allPushConstant[id];
	}

	//! 更新骨骼ubo（实例id)
	void UpdateUboBone(size_t id, std::vector<Matrix4>& trans)
	{
		assert(trans.size() <= NUM_MAX_JOINT);

		size_t size = sizeof(Matrix4) * trans.size();
		size_t index = id * NUM_MAX_FRAME_IN_FLIGHT + _currentFrame;

		void* data;
		vkMapMemory(_device, _ubBoneMemory[index], 0, size, 0, &data);
		memcpy(data, trans.data(), size);
		vkUnmapMemory(_device, _ubBoneMemory[index]);
	}

	//! 返回可用蒙皮id（注意设置不可用）
	size_t GetUboBoneFree()
	{
		for (size_t i = 0; i < _mapBoneUse.size(); ++i)
		{
			if (!_mapBoneUse[i])
				return i;
		}
		log("无可用骨骼ub！");
		return -1;
	}
	//! 设置蒙皮id可用
	void SetUboBoneFree(size_t id)
	{
		assert(_mapBoneUse[id]);
		_mapBoneUse[id] = false;
	}
	//! 设置蒙皮id占用（描述符创建时就已经映射）
	void SetUboBoneUse(size_t id)
	{
		assert(!_mapBoneUse[id]);
		_mapBoneUse[id] = true;
	}


	//! 真正的创建一个纹理，失败返回0
	size_t CreateTextureReal(Image* image, bool delete_image);

	/**
	* @brief 创建Texture
	* @note 如果图像已创建，则直接返回id。失败返回0
	* @note 空路径返回0
	*/
	size_t CreateTexture(std::string_view path_name);


	//! 创建Canvas（2d管线资源）
	void CreateCanvas(size_t id, const std::array<Image*, NUM_MIPMAP_2D>& vec_image);

	Canvas* GetCanvas(size_t id)
	{
		if (id >= _2d._allCanvas.size())
			return nullptr;
		return _2d._allCanvas[id];
	}

	size_t GetCanvasSize()
	{
		return _2d._allCanvas.size();
	}

	//! 真正的创建一个2d管线纹理
	Texture CreateTexture2D(const std::array<Image*, NUM_MIPMAP_2D>& vec_image);

	//! 更新纹理区域（自动生成mipmap）
	// 仅更新2d的动态纹理
	// 必须通过暂存缓冲更新
	void UpdateTexture2D(Texture tex, const PointU& xy, Image* image, const RectU& rect);

	//！导出交换链图像
	void ScreenShot(std::string_view path_name)
	{
		uint32_t width = _extentSwapChain.width;
		uint32_t height = _extentSwapChain.height;
		bool support_blit = true;

		//检查是否支持 blit操作
		VkFormatProperties format_props;

		vkGetPhysicalDeviceFormatProperties(_physicalDevice, _formatSwapChainImage, &format_props);
		if (!(format_props.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_SRC_BIT))
		{
			log("不支持blit，将使用copy替代！");
			support_blit = false;
		}

		//检查是否支持 blit到线性image
		vkGetPhysicalDeviceFormatProperties(_physicalDevice, VK_FORMAT_R8G8B8A8_UNORM, &format_props);
		if (!(format_props.linearTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT))
		{
			log("不支持blit到线性布局image，将使用copy替代！");
			support_blit = false;
		}

		//当前交换链图像
		VkImage src_image = _allImageSwapChain[_currentFrame];

		//创建线性布局目标图像
		VkImageCreateInfo create_info{};
		create_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
		create_info.imageType = VK_IMAGE_TYPE_2D;
		create_info.format = VK_FORMAT_R8G8B8A8_UNORM;
		create_info.extent.width = width;
		create_info.extent.height = height;
		create_info.extent.depth = 1;
		create_info.arrayLayers = 1;
		create_info.mipLevels = 1;
		create_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		create_info.samples = VK_SAMPLE_COUNT_1_BIT;
		create_info.tiling = VK_IMAGE_TILING_LINEAR;
		create_info.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;

		VkImage dst_image;
		if (vkCreateImage(_device, &create_info, nullptr, &dst_image) != VK_SUCCESS)
		{
			log_err0("创建dst_image失败！");
			return;
		}
		//创建内存内存
		VkMemoryRequirements memRequirements;
		VkMemoryAllocateInfo memAllocInfo{};
		VkDeviceMemory dstImageMemory;
		vkGetImageMemoryRequirements(_device, dst_image, &memRequirements);
		memAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		memAllocInfo.allocationSize = memRequirements.size;
		//内存本地可见，且可作为复制目标
		memAllocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
		if (vkAllocateMemory(_device, &memAllocInfo, nullptr, &dstImageMemory) != VK_SUCCESS)
		{
			log_err0("分配指定内存失败！");
			return;
		}
		if (vkBindImageMemory(_device, dst_image, dstImageMemory, 0) != VK_SUCCESS)
		{
			log_err0("绑定图像与内存失败！");
			return;
		}

		//将dst_image变为传输目标状态
		TransitionImageLayout(dst_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1);

		//将src_image变为传输源状态
		TransitionImageLayout(src_image, _formatSwapChainImage,
			VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, 1);

		//
		VkCommandBuffer commandBuffer = BeginSingleTimeCommands();
		if (support_blit)
		{
			VkOffset3D blitSize;
			blitSize.x = width;
			blitSize.y = height;
			blitSize.z = 1;
			VkImageBlit imageBlitRegion{};
			imageBlitRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageBlitRegion.srcSubresource.layerCount = 1;
			imageBlitRegion.srcOffsets[1] = blitSize;
			imageBlitRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageBlitRegion.dstSubresource.layerCount = 1;
			imageBlitRegion.dstOffsets[1] = blitSize;

			vkCmdBlitImage(
				commandBuffer,
				src_image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1,
				&imageBlitRegion,
				VK_FILTER_NEAREST);
		}
		else
		{
			VkImageCopy imageCopyRegion{};
			imageCopyRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageCopyRegion.srcSubresource.layerCount = 1;
			imageCopyRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageCopyRegion.dstSubresource.layerCount = 1;
			imageCopyRegion.extent.width = width;
			imageCopyRegion.extent.height = height;
			imageCopyRegion.extent.depth = 1;

			vkCmdCopyImage(
				commandBuffer,
				src_image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1,
				&imageCopyRegion);
		}
		EndSingleTimeCommands(commandBuffer);

		//将dst_image变为 生成状态
		TransitionImageLayout(dst_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_GENERAL, 1);

		//将src_image变为 初始状态
		TransitionImageLayout(src_image, _formatSwapChainImage,
			VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, 1);


		//返回图像布局
		VkImageSubresource sub_res{ VK_IMAGE_ASPECT_COLOR_BIT, 0, 0 };
		VkSubresourceLayout sub_res_layout;
		vkGetImageSubresourceLayout(_device, dst_image, &sub_res, &sub_res_layout);

		//映射内存
		const char* data;
		vkMapMemory(_device, dstImageMemory, 0, VK_WHOLE_SIZE, 0, (void**)&data);
		data += sub_res_layout.offset;

		//交换链可能是BGR格式（其他均使用RGBA）
		bool color_bgr = false;
		if (!support_blit)
		{
			std::vector<VkFormat> formatsBGR = { VK_FORMAT_B8G8R8A8_SRGB, VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_B8G8R8A8_SNORM };
			color_bgr = (std::find(formatsBGR.begin(), formatsBGR.end(), _formatSwapChainImage) != formatsBGR.end());
		}
		Image* image = createImage({ width, height }, ColorDef::CYAN);
		uint32_t* p = image->GetData();
		//复制像素（a通道并未填充，需要自己赋ff）
		for (uint32_t y = 0; y < height; y++)
		{
			uint32_t* row = (uint32_t*)data;
			for (uint32_t x = 0; x < width; x++)
			{
				if (color_bgr)
				{//颜色转换
					uint32_t abgr = ARGB::ToABGR(*row);
					*p = 0xff000000 | (abgr << 8 >> 8);
				}
				else
				{
					*p = *row;
				}
				++p;
				++row;
			}
			data += sub_res_layout.rowPitch;
		}
		saveImage(image, path_name);
		delete image;

		//清理资源
		vkUnmapMemory(_device, dstImageMemory);
		vkFreeMemory(_device, dstImageMemory, nullptr);
		vkDestroyImage(_device, dst_image, nullptr);
	}

	//！导出图像
	void ExportTexture(Texture tex, std::string_view path_name)
	{
		uint32_t width = tex._width;
		uint32_t height = tex._height;
		bool support_blit = true;

		//检查是否支持 blit操作
		VkFormatProperties format_props;

		vkGetPhysicalDeviceFormatProperties(_physicalDevice, VK_FORMAT_R8G8B8A8_UNORM, &format_props);
		if (!(format_props.optimalTilingFeatures & VK_FORMAT_FEATURE_BLIT_SRC_BIT))
		{
			log("不支持blit，将使用copy替代！");
			support_blit = false;
		}

		//检查是否支持 blit到线性image
		vkGetPhysicalDeviceFormatProperties(_physicalDevice, VK_FORMAT_R8G8B8A8_UNORM, &format_props);
		if (!(format_props.linearTilingFeatures & VK_FORMAT_FEATURE_BLIT_DST_BIT))
		{
			log("不支持blit到线性布局image，将使用copy替代！");
			support_blit = false;
		}

		//创建线性布局目标图像
		VkImageCreateInfo create_info{};
		create_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
		create_info.imageType = VK_IMAGE_TYPE_2D;
		create_info.format = VK_FORMAT_R8G8B8A8_UNORM;
		create_info.extent.width = width;
		create_info.extent.height = height;
		create_info.extent.depth = 1;
		create_info.arrayLayers = 1;
		create_info.mipLevels = 1;
		create_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		create_info.samples = VK_SAMPLE_COUNT_1_BIT;
		create_info.tiling = VK_IMAGE_TILING_LINEAR;
		create_info.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;

		VkImage dst_image;
		if (vkCreateImage(_device, &create_info, nullptr, &dst_image) != VK_SUCCESS)
		{
			log_err0("创建dst_image失败！");
			return;
		}
		//创建图像内存
		VkMemoryRequirements memRequirements;
		VkMemoryAllocateInfo memAllocInfo{};
		VkDeviceMemory dstImageMemory;
		vkGetImageMemoryRequirements(_device, dst_image, &memRequirements);
		memAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		memAllocInfo.allocationSize = memRequirements.size;
		//内存本地可见，且可作为复制目标
		memAllocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
		if (vkAllocateMemory(_device, &memAllocInfo, nullptr, &dstImageMemory) != VK_SUCCESS)
		{
			log_err0("分配指定内存失败！");
			return;
		}
		if (vkBindImageMemory(_device, dst_image, dstImageMemory, 0) != VK_SUCCESS)
		{
			log_err0("绑定图像与内存失败！");
			return;
		}

		VkImage src_image = tex._textureImage;

		//将dst_image变为传输目标状态
		TransitionImageLayout(dst_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1);

		//将src_image变为传输源状态
		TransitionImageLayout(src_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, 1);

		//
		VkCommandBuffer commandBuffer = BeginSingleTimeCommands();
		if (support_blit)
		{
			VkOffset3D blitSize;
			blitSize.x = width;
			blitSize.y = height;
			blitSize.z = 1;
			VkImageBlit imageBlitRegion{};
			imageBlitRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageBlitRegion.srcSubresource.layerCount = 1;
			imageBlitRegion.srcOffsets[1] = blitSize;
			imageBlitRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageBlitRegion.dstSubresource.layerCount = 1;
			imageBlitRegion.dstOffsets[1] = blitSize;

			vkCmdBlitImage(
				commandBuffer,
				src_image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1,
				&imageBlitRegion,
				VK_FILTER_NEAREST);
		}
		else
		{
			VkImageCopy imageCopyRegion{};
			imageCopyRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageCopyRegion.srcSubresource.layerCount = 1;
			imageCopyRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageCopyRegion.dstSubresource.layerCount = 1;
			imageCopyRegion.extent.width = width;
			imageCopyRegion.extent.height = height;
			imageCopyRegion.extent.depth = 1;

			vkCmdCopyImage(
				commandBuffer,
				src_image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
				dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
				1,
				&imageCopyRegion);
		}
		EndSingleTimeCommands(commandBuffer);

		//将dst_image变为 生成状态
		TransitionImageLayout(dst_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_GENERAL, 1);

		//将src_image变为 初始状态
		TransitionImageLayout(src_image, VK_FORMAT_R8G8B8A8_UNORM,
			VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, 1);


		//返回图像布局
		VkImageSubresource sub_res{ VK_IMAGE_ASPECT_COLOR_BIT, 0, 0 };
		VkSubresourceLayout sub_res_layout;
		vkGetImageSubresourceLayout(_device, dst_image, &sub_res, &sub_res_layout);

		//映射内存
		const char* data;
		vkMapMemory(_device, dstImageMemory, 0, VK_WHOLE_SIZE, 0, (void**)&data);
		data += sub_res_layout.offset;

		Image* image = createImage({ width, height }, ColorDef::CYAN);
		uint32_t* p = image->GetData();
		//复制像素（a通道并未填充，需要自己赋ff）
		for (uint32_t y = 0; y < height; y++)
		{
			uint32_t* row = (uint32_t*)data;
			for (uint32_t x = 0; x < width; x++)
			{
				*p = *row;
				++p;
				++row;
			}
			data += sub_res_layout.rowPitch;
		}
		saveImage(image, path_name);
		delete image;

		//清理资源
		vkUnmapMemory(_device, dstImageMemory);
		vkFreeMemory(_device, dstImageMemory, nullptr);
		vkDestroyImage(_device, dst_image, nullptr);
	}

	//! 生成mipmap
	void GenerateMipmaps(VkImage image, VkFormat imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels);

	//! 最大msaa采样数
	VkSampleCountFlagBits GetMaxUsableSampleCount();

	//! 返回绘制信息
	const RenderInfo2D& GetRenderInfo2D()
	{
		return _2d._renderInfo;
	}

	const RenderInfo3D& GetRenderInfo3D()
	{
		return _renderInfo;
	}

	//! 返回当前相机
	Camera* GetCamera()
	{
		return _camera;
	}

	//! 释放操作起始
	void Release()
	{
		vkDeviceWaitIdle(_device);
		_release_swap_chain();
	}

	~VK()
	{
		_delete_gfx();
		_delete_2d();

		// 3d
		for (auto& iter : _allMulModel)
		{
			for (Model* model : iter)
			{
				DeleteModel(model);
			}
		}

		vkDestroySampler(_device, _textureSampler, nullptr);
		for (auto& iter : _allTexture3D)
		{
			iter.Delete(_device);
		}
		//ubMaterial
		for (size_t i = 0; i < NUM_MAX_MATERIAL; ++i)
		{
			vkDestroyBuffer(_device, _ubMaterial[i], nullptr);
			vkFreeMemory(_device, _ubMaterialMemory[i], nullptr);
		}

		//ub
		for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; i++)
		{
			vkDestroyBuffer(_device, _uniformBuffers[i], nullptr);
			vkFreeMemory(_device, _uniformBuffersMemory[i], nullptr);
		}
		vkDestroyDescriptorPool(_device, _descriptorPool, nullptr);
		vkDestroyDescriptorSetLayout(_device, _descriptorSetLayout, nullptr);
		//ub bone
		for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT * NUM_MAX_BONE; i++)
		{
			vkDestroyBuffer(_device, _ubBone[i], nullptr);
			vkFreeMemory(_device, _ubBoneMemory[i], nullptr);
		}
		vkDestroyDescriptorPool(_device, _descriptorPoolBone, nullptr);
		vkDestroyDescriptorSetLayout(_device, _descriptorSetLayoutBone, nullptr);

		for (size_t i = 0; i < NUM_MAX_FRAME_IN_FLIGHT; ++i)
		{
			vkDestroySemaphore(_device, _allSemaphoreImageAvailable[i], nullptr);
			vkDestroySemaphore(_device, _allSemaphoreRenderFinished[i], nullptr);
			vkDestroyFence(_device, _allFenceInFlight[i], nullptr);
		}

		vkDestroyCommandPool(_device, _commandPool, nullptr);

		vkDestroyPipeline(_device, _graphicsPipeline, nullptr);
		vkDestroyPipelineLayout(_device, _pipelineLayout, nullptr);
		//bone
		vkDestroyPipeline(_device, _graphicsPipelineBone, nullptr);
		vkDestroyPipelineLayout(_device, _pipelineLayoutBone, nullptr);

		vkDestroyRenderPass(_device, _renderPass, nullptr);


		vkDestroySurfaceKHR(_instance, _surface, nullptr);
		vkDestroyDevice(_device, nullptr);

		if (ENABLE_VALIDATION_LAYERS)
			DestroyDebugUtilsMessengerEXT(_instance, _debugMessenger, nullptr);

		vkDestroyInstance(_instance, nullptr);
	}
private:
	VkInstance _instance;							//vk实例
	std::vector<VkExtensionProperties> _allExtension;	//所有扩展，返回获得
	std::vector<VkLayerProperties> _allLayer;			//所有层，返回获得
	std::vector<const char*> _allValidationLayer;		//验证层，手动设置
	VkPhysicalDevice _physicalDevice;				//所选物理设备
	std::vector<VkPhysicalDevice> _allPhysicalDevice;	//所有物理设备
	VkDevice _device;								//逻辑设备
	VkQueue _graphicsQueue;							//图形队列
	VkSurfaceKHR _surface;							//窗口表面
	VkQueue _presentQueue;							//呈现队列
	std::vector<const char*> _allDeviceExtension;		//物理设备所需扩展，手动设置
	VkSwapchainKHR _swapChain;						//交换链
	std::vector<VkImage> _allImageSwapChain;				//交换链图像
	VkFormat _formatSwapChainImage;					//交换链图像格式
	VkExtent2D _extentSwapChain;					//交换链范围
	std::vector<VkImageView> _allImageViewSwapChain;		//交换链图像视图
	VkRenderPass _renderPass;						//渲染流程
	VkPipelineLayout _pipelineLayout;				//管线布局
	VkPipelineLayout _pipelineLayoutBone;			//管线布局（骨骼动画）
	VkPipeline _graphicsPipeline;					//图形管线
	VkPipeline _graphicsPipelineBone;				//图形管线（骨骼动画）
	std::vector<VkFramebuffer> _allFrameBufferSwapChain;	//交换链帧缓冲区
	VkCommandPool _commandPool;						//命令池
	std::vector<VkCommandBuffer> _allCommandBuffer;		//命令缓冲区（依赖于命令池，自动释放）
	std::vector<VkSemaphore> _allSemaphoreImageAvailable;//同步对象（交换链图像可用）
	std::vector<VkSemaphore> _allSemaphoreRenderFinished;//同步对象（绘制完成）
	std::vector<VkFence> _allFenceInFlight;				//同步对象（绘制过程）
	uint32_t _currentFrame;							//当前帧
	bool _bFrameBufferResize;						//帧缓冲大小发生变化
	VkDebugUtilsMessengerEXT _debugMessenger;		//调试信使
	VkDescriptorSetLayout _descriptorSetLayout;		//描述符集合布局
	VkDescriptorSetLayout _descriptorSetLayoutBone;	//描述符集合布局（骨骼动画）
	std::vector<VkBuffer> _uniformBuffers;				//统一缓冲
	std::vector<VkDeviceMemory> _uniformBuffersMemory;	//统一缓冲内存
	VkDescriptorPool _descriptorPool;				//描述符池
	VkDescriptorPool _descriptorPoolBone;			//描述符池（带骨骼动画）
	std::vector<VkDescriptorSet> _descriptorSets;		//所有描述符集
	std::vector<VkDescriptorSet> _descriptorSetsBone;	//所有描述符集（带骨骼动画）
	VkSampler _textureSampler;						//纹理采样器
	VkImage _depthImage;							//深度图像
	VkDeviceMemory _depthImageMemory;				//深度图像内存
	VkImageView _depthImageView;					//深度图像视图
	std::array<PushConstantData, NUM_MAX_ACTOR> _allPushConstant;//常量缓冲
	size_t _curPushConstant;						//当前使用 常量缓冲 下标
	Camera* _camera;								//当前摄像机（设置vp矩阵）
	Camera _cameraDefault;							//默认相机
	std::vector<Texture> _allTexture3D;					//3d使用的所有贴图
	std::unordered_map<std::string, size_t> _mapPath2Texture;	//文件路径 -> 纹理下标
	std::vector<VkBuffer> _ubMaterial;					//材质缓冲
	std::vector<VkDeviceMemory> _ubMaterialMemory;		//材质缓冲内存
	std::vector<Material> _allMaterial;					//所有已添加材质（计数和避免重复）
	std::vector<VkBuffer> _ubBone;						//骨骼ub
	std::vector<VkDeviceMemory> _ubBoneMemory;			//骨骼ub内存
	std::vector<bool> _mapBoneUse;						//骨骼ub使用表
	std::vector<Primitive> _allPrimitive;				//所有图元
	VkSampleCountFlagBits _msaaSamples;				//msaa采样数
	VkImage _colorImage;								//离屏图像
	VkDeviceMemory _colorImageMemory;				//离屏图像内存
	VkImageView _colorImageView;						//离屏图像视图
	RenderInfo3D _renderInfo;
	//图元在描述符的实际下标如下：
	//index = _idPrimitive * NUM_MAX_FRAME_IN_FLIGHT + _currentFrame;
	VK2D _2d;										//2d管线
	VKGfx _gfx;										// gfx管线
	std::vector<std::vector<Model*>> _allMulModel;// 3d可绘制实例

	void _init(GLFWwindow* window)
	{
		_curPushConstant = 0;
		//
		_camera = &_cameraDefault;
		//
		_check_extension();
		_check_layer();
		_create_instance();
		_create_debug_messenger();
		_create_surface(window);
		//创建物理设备前，需要先创建surface
		_create_physical_device();
		_create_logical_device();
		_create_swap_chain(window);
		_create_image_view();

		_create_render_pass();
		_create_descriptor_set_layout();
		_create_graphics_pipeline();

		_create_descriptor_set_layout_bone();
		_create_graphics_pipeline_bone();

		_create_command_pool();
		_create_color_resources();
		_create_depth_resources();
		_create_frame_buffer();

		_create_texture_sampler();

		//vertex index tex

		_create_uniform_buffers();
		_create_descriptor_pool();
		_create_descriptor_sets();

		//---------bone----------------
		_create_ub_bone();
		_create_descriptor_pool_bone();
		_create_descriptor_sets_bone();

		_create_command_buffer();
		_create_sync_objects();

		//创建默认3d管线贴图
		Image* image = createImage({ 32, 32 }, ColorDef::GRAY);
		size_t id = CreateTextureReal(image, true);
		assert(id == 0);
		_mapPath2Texture[""] = 0;

		//默认材质
		ModelObjectMaterial m;
		m._material._diffuseAlbedo = { 1.0f, 1.0f, 1.0f ,1.0f };//漫反射率
		m._material._fresnelR0 = { 0.01f, 0.01f, 0.01f };		//菲涅耳系数
		m._material._roughness = 0.25f;	//粗糙度 
		m._materialName = "默认材质";
		m._pathTexDiffuse = "";
		m._pathTexNormal = "";
		size_t id_mat = CreatePrimitive(m);
		assert(id_mat == 0);

		_create_2d();
		_create_gfx();
	}
	//检查拓展支持数
	void _check_extension();
	//返回需要的扩展（根据验证层）
	std::vector<const char*> _get_required_extensions();
	//创建实例
	void _create_instance();
	//创建验证层
	void _check_layer();
	//检查调试层支持
	bool _check_validation_layer();

	//开启调试信使
	void _create_debug_messenger()
	{
		if (!ENABLE_VALIDATION_LAYERS)
			return;
		VkDebugUtilsMessengerCreateInfoEXT createInfo;
		PopulateDebugMessengerCreateInfo(createInfo);

		if (CreateDebugUtilsMessengerEXT(_instance, &createInfo,
			nullptr, &_debugMessenger) != VK_SUCCESS)
		{
			log_err0("开启调试信使失败！");
			return;
		}
	}

	//创建物理设备
	void _create_physical_device();

	//检查物理设备是否可用
	bool _is_device_suitable(VkPhysicalDevice device);
	//检查物理设备扩展支持
	bool _check_device_extension(VkPhysicalDevice device);
	//物理设备返回队列族
	QueueFamilyIndices _find_queue_families(VkPhysicalDevice device);

	//创建逻辑设备
	void _create_logical_device();
	//创建窗口表面
	void _create_surface(GLFWwindow* window);

	//返回交换链支持细节
	SwapChainSupportDetails _query_swap_chain_support(VkPhysicalDevice device);
	//选择交换链合适的表面格式
	VkSurfaceFormatKHR _choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& availableFormats);
	//选择交换链合适的呈现模式
	VkPresentModeKHR _choose_swap_present_mode(const std::vector<VkPresentModeKHR>& availablePresentModes);

	//选择交换链分辨率
	VkExtent2D _choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities,
		GLFWwindow* window);

	//创建交换链
	void _create_swap_chain(GLFWwindow* window);
	//创建交换链图像视图
	void _create_image_view();

	//创建绘图流程
	void _create_render_pass();
	//创建图形管道
	void _create_graphics_pipeline();

	//-------------------骨骼动画-----------------
	void _create_descriptor_set_layout_bone();//布局
	void _create_graphics_pipeline_bone();//管线
	void _create_descriptor_pool_bone();//描述符池
	void _create_descriptor_sets_bone();//描述符
	void _create_ub_bone();//统一缓冲

	//创建交换链帧缓冲区
	void _create_frame_buffer();

	//创建命令池
	void _create_command_pool();
	//创建命令缓冲区
	void _create_command_buffer();

	//创建同步对象
	void _create_sync_objects();

	//记录命令
	void _record_command_buffer(VkCommandBuffer command_buffer, uint32_t index_image,
		const std::vector<DrawCall>& list_dc, const std::vector<DrawCall>& list_dc_translucent);
public:
	//重建交换链
	void _rebuild_swap_chain(GLFWwindow* window);
private:
	//释放交换链相关资源
	void _release_swap_chain();


	//创建描述符布局（管线依赖）
	void _create_descriptor_set_layout();

	//创建统一缓冲
	void _create_uniform_buffers();

	//更新统一缓冲
	void _update_uniform_buffer(uint32_t currentImage);

	//创建描述符池
	void _create_descriptor_pool();

	//创建描述符集（现在只分配而不构建）
	void _create_descriptor_sets();

	// 创建纹理采样器
	void _create_texture_sampler();
	//创建深度缓存资源
	void _create_depth_resources();
	//创建msaa资源
	void _create_color_resources()
	{
		VkFormat colorFormat = _formatSwapChainImage;

		CreateImage(_extentSwapChain.width, _extentSwapChain.height, 1, _msaaSamples, colorFormat,
			VK_IMAGE_TILING_OPTIMAL,
			VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
			VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, _colorImage, _colorImageMemory);
		_colorImageView = CreateImageView(_colorImage, colorFormat, VK_IMAGE_ASPECT_COLOR_BIT, 1);
	}
	//2d管线
	void _create_2d();
	void _delete_2d();

	// gfx管线
	void _create_gfx();
	void _delete_gfx();

	bool _check_gfx_vertex(VertexBuffer& vb_old);
public:

	void GfxLock()
	{
		for (VertexBuffer& vb : _gfx._arrVB)
		{
			for (auto& iter : vb._frame)
				iter._index = 0;
		}
		for (VertexBuffer& vb : _gfx._arrVB)
		{
			vb.Lock(_device);
		}
	}
	void GfxUnlock()
	{
		for (VertexBuffer& vb : _gfx._arrVB)
		{
			vb.Unlock(_device);
		}
	}

	void GfxPushDot(const VertexGfx& v)
	{
		bool opaque = isColorOpaque(v._color);
		VertexBuffer& vb = _gfx._arrVB[0 + !opaque * NUM_GFX_HALF];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v);
	}
	void GfxPushLine(const VertexGfx& v0, const VertexGfx& v1)
	{
		bool opaque = isColorOpaque(v0._color) && isColorOpaque(v1._color);
		VertexBuffer& vb = _gfx._arrVB[1 + !opaque * NUM_GFX_HALF];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v0);
		vb[_currentFrame].PushDot(v1);
	}
	void GfxPushTriangle(const VertexGfx& v0, const VertexGfx& v1, const VertexGfx& v2)
	{
		bool opaque = isColorOpaque(v0._color) && isColorOpaque(v1._color) && isColorOpaque(v2._color);
		VertexBuffer& vb = _gfx._arrVB[2 + !opaque * NUM_GFX_HALF];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v0);
		vb[_currentFrame].PushDot(v1);
		vb[_currentFrame].PushDot(v2);
	}
	void GfxPushDot2D(const VertexGfx& v)
	{
		bool opaque = isColorOpaque(v._color);
		VertexBuffer& vb = _gfx._arrVB[0 + !opaque * NUM_GFX_HALF + NUM_GFX_QUAD];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v);
	}
	void GfxPushLine2D(const VertexGfx& v0, const VertexGfx& v1)
	{
		bool opaque = isColorOpaque(v0._color) && isColorOpaque(v1._color);
		VertexBuffer& vb = _gfx._arrVB[1 + !opaque * NUM_GFX_HALF + NUM_GFX_QUAD];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v0);
		vb[_currentFrame].PushDot(v1);
	}
	void GfxPushTriangle2D(const VertexGfx& v0, const VertexGfx& v1, const VertexGfx& v2)
	{
		bool opaque = isColorOpaque(v0._color) && isColorOpaque(v1._color) && isColorOpaque(v2._color);
		VertexBuffer& vb = _gfx._arrVB[2 + !opaque * NUM_GFX_HALF + NUM_GFX_QUAD];
		if (!_check_gfx_vertex(vb))
			return;
		vb[_currentFrame].PushDot(v0);
		vb[_currentFrame].PushDot(v1);
		vb[_currentFrame].PushDot(v2);
	}

	Coor* GetRootCoor(size_t index);

	size_t GetMulModelSize() { return _allMulModel.size(); }
	std::vector<Model*>& GetMulModel(size_t i)
	{
		return _allMulModel[i];
	}
	void AddMulModel(std::vector<Model*>& vec)
	{
		_allMulModel.push_back(vec);
	}
};

extern VK* g_vk;

}


#endif