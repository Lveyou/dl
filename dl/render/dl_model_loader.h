/**
* @file		dl_model_loader.ixx
* @brief	模型加载器
*
*
* @version	1.0
* @author	lveyou
* @date		22-09-02
*
* @note		支持obj、gltf
*/
#pragma once

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>
#define TINYGLTF_IMPLEMENTATION
#include <tiny_gltf.h>

#include "io/dl_json.h"

namespace dl
{
	struct equal_idx
	{
		bool operator()(const tinyobj::index_t& a, const tinyobj::index_t& b) const
		{
			return a.vertex_index == b.vertex_index
				&& a.texcoord_index == b.texcoord_index
				&& a.normal_index == b.normal_index;
		}
	};

	struct hash_idx
	{
		size_t operator()(const tinyobj::index_t& a) const
		{
			return ((a.vertex_index
				^ a.texcoord_index << 1) >> 1)
				^ (a.normal_index << 1);
		}
	};

	inline float ShininessToRoughness(float Ypoint)
	{
		float a = -1;
		float b = 2;

		float c;
		c = (Ypoint / 100) - 1;

		float D;
		D = b * b - (4 * a * c);

		float x1;
		x1 = (-b + sqrt(D)) / (2 * a);

		return x1;
	}

class ModelLoader
{
public:
	std::vector<ModelObject*> Load(std::string_view path_name, std::string_view res_name)
	{
		std::string ext = File::GetExtension(path_name);
		if (ext == "obj")
			return _load_obj(path_name);
		else if (ext == "glb")
			return _load_gltf(path_name, res_name, true);
		else if (ext == "gltf")
			return _load_gltf(path_name, res_name, false);
		log_err("不支持的模型格式：{}", path_name);
		return {};
	}
private:
	std::vector<ModelObject*> _load_obj(std::string_view path_name)
	{
		std::string str_path = std::string{ path_name };
		std::string str_base = String::EraseFilename(path_name);

		const char* filename = str_path.c_str();
		const char* basepath = str_base.c_str();
		bool triangulate = true;

		log_info("开始加载obj文件：{}，{}", filename, basepath);

		tinyobj::attrib_t attrib; // 所有的数据放在这里
		std::vector<tinyobj::shape_t> shapes;// 子模型
		std::vector<tinyobj::material_t> materials;

		std::string warn;
		std::string err;

		bool b_read = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filename,
			basepath, triangulate);

		// 打印错误
		if (!warn.empty())
			log_warn("{}", warn);

		if (!err.empty())
			log_warn("{}", err);

		if (!b_read)
		{
			log_err("读取obj文件失败：{}", path_name);
			return {};
		}
		log_info("顶点数：{}", attrib.vertices.size() / 3);
		log_info("法线数：{}", attrib.normals.size() / 3);
		log_info("UV数：{}", attrib.texcoords.size() / 2);
		log_info("子模型数：{}", shapes.size());
		log_info("材质数：{}", materials.size());

		// 读取配置
		bool is_axis_up_z = false;
		{
			Json::DisableLog l;
			json j = Json::Parse(String::ReplaceExtension(path_name, "json"));
			if (!j.is_null())
			{
				std::string str;
				if (Json::Get(j, "axis_up", str))
				{
					if (str == "z")
						is_axis_up_z = true;
				}
			}
		}

		// obj只有一个ModelObject
		std::vector<ModelObject*> ret;
		ModelObject* model_object = new ModelObject;
		std::vector<Vertex>& mo_vertices = model_object->_allVertex;
		std::vector<uint32_t>& mo_indices = model_object->_allIndex;
		std::vector<ModelObjectMaterial>& mo_material = model_object->_allMaterial;
		ret.push_back(model_object);

		//------------------获取材质-------------------
		mo_material.resize(materials.size());
		for (size_t i = 0; i < materials.size(); ++i)
		{
			tinyobj::material_t m = materials[i];
			log_info("材质：{}，{}", i, m.name);

			ModelObjectMaterial& material = mo_material[i];
			material._materialName = m.name;

			material._material._diffuseAlbedo = { m.diffuse[0], m.diffuse[1], m.diffuse[2], 1.0f };
			material._material._fresnelR0 = { m.specular[0], m.specular[1], m.specular[2] };
			material._material._roughness = ShininessToRoughness(m.shininess);

			if (!m.diffuse_texname.empty())
				material._pathTexDiffuse = str_base + m.diffuse_texname;
			if (!m.normal_texname.empty())// 注意这里凹凸贴图（bump_texname）更常见
				material._pathTexNormal = str_base + m.normal_texname;
		}

		//------------------获取模型-------------------
		// 按 材质 放入面的顶点
		std::vector<std::vector<tinyobj::index_t>> all_sub;
		all_sub.resize(1 + materials.size());// 0为默认

		for (size_t i = 0; i < shapes.size(); i++)
		{// 每一个子shape
			tinyobj::shape_t& shape = shapes[i];
			size_t num_index = shape.mesh.indices.size();
			size_t num_face = shape.mesh.num_face_vertices.size();
			log_info("读取子模型：{}，{}", i, shape.name);
			log_info("索引数：{}；面数：{}", num_index, num_face);

			//当前mesh下标（每个面递增3）
			size_t index_offset = 0;
			//每一个面
			for (size_t j = 0; j < num_face; ++j)
			{
				int index_mat = shape.mesh.material_ids[j];//每个面的材质
				std::vector<tinyobj::index_t>& sub_idx = all_sub[1 + index_mat];
				sub_idx.push_back(shape.mesh.indices[index_offset + 0]);
				if (!is_axis_up_z)
				{
					sub_idx.push_back(shape.mesh.indices[index_offset + 1]);
					sub_idx.push_back(shape.mesh.indices[index_offset + 2]);
				}
				else
				{
					sub_idx.push_back(shape.mesh.indices[index_offset + 2]);
					sub_idx.push_back(shape.mesh.indices[index_offset + 1]);
				}
				index_offset += 3;
			}
		}
		//生成子模型，并填入顶点
		std::unordered_map<tinyobj::index_t, size_t, hash_idx, equal_idx>
			uniqueVertices;//避免重复插入顶点
		size_t i = 0;
		size_t j = 0;
		for (std::vector<tinyobj::index_t>& sub_idx : all_sub)
		{
			ModelObjectSub sub;
			sub._range._offsetIndex = i;
			sub._range._countTriangle = sub_idx.size() / 3;
			sub._indexMaterial = j - 1;
			++j;
			model_object->_allSub.push_back(sub);

			for (tinyobj::index_t& idx : sub_idx)
			{
				auto iter = uniqueVertices.find(idx);
				if (iter == uniqueVertices.end())
				{
					Vertex v;
					//v
					v._pos[0] = attrib.vertices[idx.vertex_index * 3 + 0];
					if (!is_axis_up_z)
					{
						v._pos[1] = attrib.vertices[idx.vertex_index * 3 + 1];
						v._pos[2] = attrib.vertices[idx.vertex_index * 3 + 2];
					}
					else
					{
						v._pos[1] = attrib.vertices[idx.vertex_index * 3 + 2];
						v._pos[2] = attrib.vertices[idx.vertex_index * 3 + 1];
					}

					// vt
					v._uv[0] = attrib.texcoords[idx.texcoord_index * 2 + 0];
					v._uv[1] = attrib.texcoords[idx.texcoord_index * 2 + 1];
					v._uv[1] = 1.0f - v._uv[1];

					uniqueVertices[idx] = mo_vertices.size();
					mo_indices.push_back((uint32_t)mo_vertices.size());
					mo_vertices.push_back(v);
				}
				else
				{
					mo_indices.push_back((uint32_t)iter->second);
				}
				++i;
			}
		}
		log_msg("解析obj模型完成：v_{}，i_{}", mo_vertices.size(), mo_indices.size());
		return ret;
	}
	std::vector<ModelObject*> _load_gltf(
		std::string_view path_name, std::string_view res_name, bool is_glb)
	{
		tinygltf::Model model;
		tinygltf::TinyGLTF loader;
		std::string err;
		std::string warn;

		log_info("开始加载gltf文件：{}，{}", res_name, path_name);

		bool load_ok;
		if(is_glb)
			load_ok = loader.LoadBinaryFromFile(&model, &err, &warn, std::string{ path_name });
		else
			load_ok = loader.LoadASCIIFromFile(&model, &err, &warn, std::string{ path_name });


		if (!warn.empty()) 
			log_warn("{}", warn);

		if (!err.empty())
			log_err("{}", err);

		if (!load_ok)
		{
			log_err("解析gltf格式失败：{}", err);
			return {};
		}
		log_info("子模型数：{}", model.meshes.size());
		log_info("材质数：{}", model.materials.size());

		// 只生成一个ModelObject（animation可能是节点动画，暂不支持）
		bool has_bone = !model.skins.empty();

		std::vector<ModelObject*> ret;
		ModelObject* model_object = new ModelObject;
		std::vector<Vertex>& mo_vertices = model_object->_allVertex;
		std::vector<VertexBone>& mo_vertices_bone = model_object->_allVertexBone;
		std::vector<uint32_t>& mo_indices = model_object->_allIndex;
		std::vector<ModelObjectMaterial>& mo_material = model_object->_allMaterial;
		ret.push_back(model_object);

		// 节点变换信息
		std::vector<Matrix4> node_2_world;
		std::vector<int> mesh_2_node;
		_get_node_to_world(model, node_2_world, mesh_2_node);

		model_object->_boneData = has_bone ? new BoneData : nullptr;
		BoneData* bone_data = model_object->_boneData;

		//------------------获取材质-------------------
		mo_material.resize(model.materials.size());
		for (size_t i = 0; i < model.materials.size(); ++i)
		{
			tinygltf::Material& m = model.materials[i];
			log_info("材质：{}，{}", i, m.name);
			tinygltf::PbrMetallicRoughness& pbr = m.pbrMetallicRoughness;

			ModelObjectMaterial& material = mo_material[i];
			material._materialName = m.name;

			material._material._diffuseAlbedo = { 
				(float)pbr.baseColorFactor[0],
				(float)pbr.baseColorFactor[1],
				(float)pbr.baseColorFactor[2], 1.0f };
			material._material._fresnelR0 = { 
				(float)pbr.metallicFactor, (float)pbr.metallicFactor, (float)pbr.metallicFactor };
			material._material._roughness = (float)pbr.roughnessFactor;

			// 纹理导出
			auto fn_texture = [&](int index, std::string_view tag) {
				if (index == -1)
					return std::string{};
				tinygltf::Image& img = model.images[index];
				if (!img.uri.empty())
					return img.uri;

				std::string path_name = fmt::format("{}{}{}#{}.png",
					File::PathTemp(), res_name, tag, i);
				stbi_write_png(CodeCvt::Utf8ToMultiByte(path_name).c_str(),
					img.width, img.height,
					4, img.image.data(), 0);

				return path_name;
				};
			material._pathTexDiffuse = fn_texture(pbr.baseColorTexture.index, "");
			material._pathTexNormal = fn_texture(m.normalTexture.index, "_normal");
		}


		// 按mesh读取，最后再合并
		for (size_t id_mesh = 0; id_mesh < model.meshes.size(); ++id_mesh)
		{
			tinygltf::Mesh& mesh = model.meshes[id_mesh];
			for (tinygltf::Primitive& prim : mesh.primitives)
			{
				size_t index_count;
				size_t vertex_offset = !has_bone ? mo_vertices.size() : mo_vertices_bone.size();
				size_t index_offset = mo_indices.size();
				// 索引
				{
					tinygltf::Accessor accessor = model.accessors[prim.indices];
					tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
					tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

					int byte_stride = accessor.ByteStride(buf_view);
					unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;
					
					if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT)
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							uint32_t index = *(uint32_t*)p;
							mo_indices.push_back((uint32_t)(vertex_offset + index));
							p += byte_stride;
						}
					}
					else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							uint16_t index = *(uint16_t*)p;
							mo_indices.push_back((uint32_t)(vertex_offset + index));
							p += byte_stride;
						}
					}
					else
						assert(0);
					index_count = accessor.count;
				}
				// 位置
				auto iter_pos = prim.attributes.find("POSITION");
				if(iter_pos != prim.attributes.end())
				{
					tinygltf::Accessor accessor = model.accessors[iter_pos->second];
					tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
					tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

					int byte_stride = accessor.ByteStride(buf_view);
					unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

					if (!has_bone)
					{
						mo_vertices.resize(vertex_offset + accessor.count);
						for (size_t i = 0; i < accessor.count; ++i)
						{
							Vertex& v = mo_vertices[vertex_offset + i];
							v._pos = *(Position3*)p;
							// 没有骨骼则变换到世界
							v._pos = toShorter(node_2_world[mesh_2_node[id_mesh]] * toLonger(v._pos, 1.0f));
							v._normal = {};
							v._tangent = {};
							v._uv = {};
							p += byte_stride;
						}
					}
					else
					{
						mo_vertices_bone.resize(vertex_offset + accessor.count);
						for (size_t i = 0; i < accessor.count; ++i)
						{
							VertexBone& v = mo_vertices_bone[vertex_offset + i];
							v._pos = *(Position3*)p;
							v._normal = {};
							v._tangent = {};
							v._uv = {};
							v._boneID = {};
							v._boneWeight = {};
							p += byte_stride;
						}
					}
				}
				// uv
				auto iter_uv = prim.attributes.find("TEXCOORD_0");
				if (iter_uv != prim.attributes.end())
				{
					tinygltf::Accessor accessor = model.accessors[iter_uv->second];
					tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
					tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

					int byte_stride = accessor.ByteStride(buf_view);
					unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

					if (!has_bone)
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							Vertex& v = mo_vertices[vertex_offset + i];
							v._uv = *(Position2*)p;
							p += byte_stride;
						}
					}
					else
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							VertexBone& v = mo_vertices_bone[vertex_offset + i];
							v._uv = *(Position2*)p;
							p += byte_stride;
						}
					}
				}
				// normal
				auto iter_normal = prim.attributes.find("NORMAL");
				if (iter_normal != prim.attributes.end())
				{
					tinygltf::Accessor accessor = model.accessors[iter_normal->second];
					tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
					tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

					int byte_stride = accessor.ByteStride(buf_view);
					unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

					if (!has_bone)
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							Vertex& v = mo_vertices[vertex_offset + i];
							v._normal = *(Position3*)p;
							p += byte_stride;
						}
					}
					else
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							VertexBone& v = mo_vertices_bone[vertex_offset + i];
							v._normal = *(Position3*)p;
							p += byte_stride;
						}
					}
				}
				// TANGENT
				auto iter_tangent = prim.attributes.find("TANGENT");
				if (iter_tangent != prim.attributes.end())
				{
					tinygltf::Accessor accessor = model.accessors[iter_tangent->second];
					tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
					tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

					int byte_stride = accessor.ByteStride(buf_view);
					unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

					if (!has_bone)
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							Vertex& v = mo_vertices[vertex_offset + i];
							v._tangent = *(Position3*)p;
							p += byte_stride;
						}
					}
					else
					{
						for (size_t i = 0; i < accessor.count; ++i)
						{
							VertexBone& v = mo_vertices_bone[vertex_offset + i];
							v._tangent = *(Position3*)p;
							p += byte_stride;
						}
					}
				}
				// COLOR TODO
				if (has_bone)
				{
					// JOINTS_0
					auto iter_joints = prim.attributes.find("JOINTS_0");
					if (iter_joints != prim.attributes.end())
					{
						tinygltf::Accessor accessor = model.accessors[iter_joints->second];
						tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
						tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

						int byte_stride = accessor.ByteStride(buf_view);
						unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

						assert(accessor.type == TINYGLTF_TYPE_VEC4);

						if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE)
						{
							for (size_t i = 0; i < accessor.count; ++i)
							{
								VertexBone& v = mo_vertices_bone[vertex_offset + i];
								v._boneID = { 
									(uint8_t)*(p + 0),
									(uint8_t)*(p + 1),
									(uint8_t)*(p + 2),
									(uint8_t)*(p + 3)};
								p += byte_stride;
							}
						}
						else if (accessor.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT)
						{
							for (size_t i = 0; i < accessor.count; ++i)
							{
								VertexBone& v = mo_vertices_bone[vertex_offset + i];
								v._boneID = { 
									(uint8_t)*((uint16_t*)p + 0),
									(uint8_t)*((uint16_t*)p + 1),
									(uint8_t)*((uint16_t*)p + 2),
									(uint8_t)*((uint16_t*)p + 3)};
								p += byte_stride;
							}
						}

					}
					// WEIGHTS_0
					auto iter_weights = prim.attributes.find("WEIGHTS_0");
					if (iter_weights != prim.attributes.end())
					{
						tinygltf::Accessor accessor = model.accessors[iter_weights->second];
						tinygltf::BufferView buf_view = model.bufferViews[accessor.bufferView];
						tinygltf::Buffer& buf = model.buffers[buf_view.buffer];

						int byte_stride = accessor.ByteStride(buf_view);
						unsigned char* p = buf.data.data() + buf_view.byteOffset + accessor.byteOffset;

						assert(accessor.type == TINYGLTF_TYPE_VEC4);
						assert(accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT);

						for (size_t i = 0; i < accessor.count; ++i)
						{
							VertexBone& v = mo_vertices_bone[vertex_offset + i];
							v._boneWeight = *(Position4*)p;
							if (Every::Zero(v._boneWeight))
							{
								v._boneWeight[0] = 1.0_f;
							}
							p += byte_stride;
						}
					}
				}
				ModelObjectSub sub;
				sub._range._offsetIndex = index_offset;
				sub._range._countTriangle = index_count / 3;
				sub._indexMaterial = prim.material;
				model_object->_allSub.push_back(sub);
			}
		}
		
		if (has_bone)
		{
			// node -> bone
			std::vector<int> node_2_bone;
			//读取蒙皮（只支持一个）
			//assert(model.skins.size() <= 1);
			for (size_t i = 0; i < model.skins.size() && i < 1; ++i)
			{
				const tinygltf::Skin& skin = model.skins[i];

				log_info("蒙皮，下标，根节点，骨骼数量：{}，{}，{}，{}",
					skin.name, i, skin.skeleton, skin.joints.size());
				// 记录偏移矩阵
				const tinygltf::Accessor& accessor = model.accessors[skin.inverseBindMatrices];
				tinygltf::BufferView& buf_view = model.bufferViews[accessor.bufferView];
				tinygltf::Buffer& buf = model.buffers[buf_view.buffer];
				assert(accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT);
				assert(accessor.type == TINYGLTF_TYPE_MAT4);

				float* p = (float*)(buf.data.data() + buf_view.byteOffset + accessor.byteOffset);
				bone_data->_allBoneOffset.resize(accessor.count);
				for (size_t i = 0; i < accessor.count; ++i)
				{
					bone_data->_allBoneOffset[i] = _mat4_cast(p);
					p += 16;
				}

				assert(accessor.count == skin.joints.size());
				// node -> bone
				node_2_bone.resize(model.nodes.size(), -1);
				for (size_t i = 0; i < skin.joints.size(); ++i)
				{
					int node_id = skin.joints[i];
					node_2_bone[node_id] = (int)i;
				}
				// 根节点到模型坐标
				const tinygltf::Node& node_root = model.nodes[skin.skeleton];
				bone_data->_root2Model = node_2_world[skin.skeleton];
				bone_data->_model2root = Mat::GetInverse(bone_data->_root2Model);

				// 读取Bone关系
				bone_data->_allBoneParent.resize(accessor.count, -1);
				bone_data->_allBoneJoint.resize(accessor.count);

				// 记录节点关系
				assert(node_2_bone[skin.skeleton] == 0);
				std::list<int> all_node;
				bone_data->_allBoneParent[node_2_bone[skin.skeleton]] = -1;
				all_node.push_back(skin.skeleton);
				while (!all_node.empty())
				{
					// 队首
					int node_top = all_node.front();
					all_node.pop_front();
					// 记录骨骼矩阵
					const tinygltf::Node& nn = model.nodes[node_top];
					bone_data->_allBoneJoint[node_2_bone[node_top]] =
						_get_node_joint(model, node_top);
					// 添加子节点到队尾
					for (size_t i = 0; i < nn.children.size(); ++i)
					{
						bone_data->_allBoneParent[node_2_bone[nn.children[i]]] = 
							node_2_bone[node_top];
						all_node.push_back(nn.children[i]);
					}
				}
				//父节点必须在前面
#ifndef NDEBUG
				for (size_t i = 0; i < bone_data->_allBoneParent.size(); ++i)
				{
					if (bone_data->_allBoneParent[i] != -1
						&& bone_data->_allBoneParent[i] >= i)
					{//如果 父id 大于等于 自己
						log_err("节点关系错误：自己{}先于父节点{}出现",
							i, bone_data->_allBoneParent[i]);
					}
				}
#endif
			}
			//读取动画
			for (size_t i = 0; i < model.animations.size(); ++i)
			{
				const tinygltf::Animation& ani = model.animations[i];

				std::string ani_name = ani.name;
				if (ani_name.empty())
				{
					ani_name = format("{}#{}", res_name, i);
					log_msg("动画名为空，生成名字为：{}", ani_name);
				}
				log_info("#{}{:=^32}动画", i, ani_name);
				log_info("动画通道数：{}", ani.channels.size());

				// 添加一个AnimationClip
				ModelAnimation& ani_clip = bone_data->_allAnimation[ani_name];
				// 
				ani_clip._allModelAnimationChannel.resize(ani.channels.size());
				ani_clip._t0 = std::numeric_limits<FloatTime>::max();
				ani_clip._t1 = std::numeric_limits<FloatTime>::min();

				for (size_t j = 0; j < ani.channels.size(); ++j)
				{
					const tinygltf::AnimationChannel& chn = ani.channels[j];
					ModelAnimationChannel& ani_channel = ani_clip._allModelAnimationChannel[j];
					int bone_id = node_2_bone[chn.target_node];
					ani_channel._boneId = bone_id;

					if (chn.target_path == "translation")
						ani_channel._type = ModelAnimationChannel::PathType::TRANSLATION;
					else if (chn.target_path == "rotation")
						ani_channel._type = ModelAnimationChannel::PathType::ROATATION;
					else if (chn.target_path == "scale")
						ani_channel._type = ModelAnimationChannel::PathType::SCALING;
					else if (chn.target_path == "weights")
					{
						assert(0);
					}
					else
						assert(0);

					const tinygltf::AnimationSampler& sampler = ani.samplers[chn.sampler];
					// input为时间
					std::vector<float> all_time;
					{
						const tinygltf::Accessor& accessor = model.accessors[sampler.input];
						tinygltf::BufferView& buf_view = model.bufferViews[accessor.bufferView];
						tinygltf::Buffer& buf = model.buffers[buf_view.buffer];
						assert(accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT);

						float* p = (float*)(buf.data.data() + buf_view.byteOffset + accessor.byteOffset);

						for (size_t i = 0; i < accessor.count; ++i)
						{
							if (*p < ani_clip._t0)
								ani_clip._t0 = *p;
							else if (*p > ani_clip._t1)
								ani_clip._t1 = *p;
							all_time.push_back(*p);
							++p;
						}
					}
					// input为变换
					{
						const tinygltf::Accessor& accessor = model.accessors[sampler.output];
						tinygltf::BufferView& buf_view = model.bufferViews[accessor.bufferView];
						tinygltf::Buffer& buf = model.buffers[buf_view.buffer];
						assert(accessor.componentType == TINYGLTF_COMPONENT_TYPE_FLOAT);

						float* p = (float*)(buf.data.data() + buf_view.byteOffset + accessor.byteOffset);

						switch (accessor.type)
						{
						case TINYGLTF_TYPE_VEC3:
							for (size_t i = 0; i < accessor.count; ++i)
							{
								ModelAnimationKeyFrame key;
								key._t = all_time[i];
								key._transform = toLonger(*(Position3*)p);
								ani_channel._allKeyFrame.push_back(key);
								p += 3;
							}
							break;
						case TINYGLTF_TYPE_VEC4:
							for (size_t i = 0; i < accessor.count; ++i)
							{
								ModelAnimationKeyFrame key;
								key._t = all_time[i];
								key._transform = *(Position4*)p;
								ani_channel._allKeyFrame.push_back(key);
								p += 4;
							}
							break;
						default:
							assert(0);
							break;
						}
					}
				}
			}
		}


		//子网格合并
		if (true)
		{//合并网格连续，且材质相同的项
			std::vector<ModelObjectSub> vec_sub;
			ModelObjectSub* pre = nullptr;
			//
			for (auto iter = model_object->_allSub.begin();
				iter != model_object->_allSub.end(); ++iter)
			{
				ModelObjectSub& sub = *iter;

				if (pre
					&& sub._indexMaterial == pre->_indexMaterial
					&& (sub._range._offsetIndex
						== pre->_range._offsetIndex + pre->_range._countTriangle * 3))
				{//是连续的
					pre->_range._countTriangle += sub._range._countTriangle;
				}
				else
				{
					vec_sub.push_back(sub);
					pre = &vec_sub.back();
				}
			}
			log_info("子网格合并：{}->{}", model_object->_allSub.size(), vec_sub.size());
			for (ModelObjectSub& sub : vec_sub)
			{
				log_info("合并后网格，起始：{}，三角数：{}，材质：{}",
					sub._range._offsetIndex, sub._range._countTriangle, sub._indexMaterial);
			}

			std::swap(model_object->_allSub, vec_sub);
			int pause = 3;
		}

		if (!has_bone)
		{
			assert(mo_vertices_bone.empty());
		}
		else
		{
			assert(mo_vertices.empty());
			assert(bone_data->_allBoneParent.size() 
				== bone_data->_allBoneJoint.size());
		}


		log_msg("解析gltf模型完成：v_{}，i_{}", 
			!has_bone ? mo_vertices.size() : mo_vertices_bone.size(),
			mo_indices.size());
		return ret;
	}

	//
	void _get_node_to_world(const tinygltf::Model& model,
		std::vector<Matrix4>& node_2_world, std::vector<int>& mesh_2_node)
	{
		node_2_world.resize(model.nodes.size());
		mesh_2_node.resize(model.meshes.size());

		Matrix4 mat;
		mat.Identity();
		const tinygltf::Scene& scene = 
			model.scenes[model.defaultScene > -1 ? model.defaultScene : 0];

		for (size_t i = 0; i < scene.nodes.size(); ++i)
		{
			_process_node(model, scene.nodes[i], mat, node_2_world, mesh_2_node);
		}
	}

	Joint _get_node_joint(const tinygltf::Model& model, int node)
	{
		Joint ret;
		const tinygltf::Node& nn = model.nodes[node];

		if (nn.translation.size() == 3)
			ret._t = _vec3_cast(nn.translation);
		if (nn.rotation.size() == 4)
			ret._r = _vec4_cast(nn.rotation);
		if (nn.scale.size() == 3)
			ret._s = _vec3_cast(nn.scale);
		// 官方示例是都读了的
		if (nn.matrix.size() == 16)
			ret._mat = _mat4_cast(nn.matrix);

		return ret;
	}

	Matrix4 _get_node_to_parent(const tinygltf::Model& model, int node)
	{
		const tinygltf::Node& nn = model.nodes[node];

		Matrix4 mat = Mat::CreateIdentity();
		if (nn.translation.size() == 3)
			mat *= Mat::CreateTranslation(_vec3_cast(nn.translation));
		if (nn.rotation.size() == 4)
			mat *= Mat::CreateRotation(_vec4_cast(nn.rotation));
		if (nn.scale.size() == 3)
			mat *= Mat::CreateScaling(_vec3_cast(nn.scale));
		if (nn.matrix.size() == 16)
			mat *= _mat4_cast(nn.matrix);
		return mat;
	}
	//递归遍历node
	void _process_node(const tinygltf::Model& model,
		int node, Matrix4& par_to_world,
		std::vector<Matrix4>& node_2_world, std::vector<int>& mesh_2_node)
	{
		const tinygltf::Node& nn = model.nodes[node];
		Matrix4 this_to_world = par_to_world * _get_node_to_parent(model, node);

		node_2_world[node] = this_to_world;
		if (nn.mesh > -1)
			mesh_2_node[nn.mesh] = node;

		//继续遍历所有子节点（广度优先）
		for (size_t i = 0; i < nn.children.size(); ++i)
		{
			_process_node(model, nn.children[i], this_to_world,
				node_2_world, mesh_2_node);
		}
	}

	Position3 _vec3_cast(const std::vector<double>& vec3)
	{
		if (vec3.size() != 3)
		{
			assert(0);
			return {};
		}
		Position3 ret;
		for (size_t i = 0; i < 3; ++i)
		{
			ret[i] = (Float)vec3[i];
		}
		return ret;
	}
	Position4 _vec4_cast(const std::vector<double>& vec4)
	{
		if (vec4.size() != 4)
		{
			assert(0);
			return {};
		}
		Position4 ret;
		for (size_t i = 0; i < 4; ++i)
		{
			ret[i] = (Float)vec4[i];
		}
		return ret;
	}
	

	Matrix4 _mat4_cast(const std::vector<double>& matrix)
	{
		if (matrix.size() != 16)
		{
			assert(0);
			return Mat::CreateIdentity();
		}
		Matrix4 ret;
		for (size_t i = 0; i < 16; ++i)
		{
			ret.At(i) = (Float)matrix[i];
		}
		return ret;
	}
	Matrix4 _mat4_cast(float* p)
	{
		Matrix4 ret;
		for (size_t i = 0; i < 16; ++i)
		{
			ret.At(i) = (Float)p[i];
		}
		return ret;
	}

};

ModelLoader* g_modelLoader;

}
