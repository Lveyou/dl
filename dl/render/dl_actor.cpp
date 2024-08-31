#include "dl_actor.h"

#ifndef DL_DISABLE_RENDER
#include "system/dl_time.h"
#include "render/dl_model_data.h"
#include "vk/dl_vk.h"
#include "dl_physics.h"

namespace dl
{

void Actor::Update(FloatTime dt /*= 0*/)
{
	if (!_modelAnimationInstance)
	{
		log_warn0("角色没有蒙皮动画，不需要调用Update！");
		return;
	}
	//更新蒙皮
	//更新对应位置ubo
	if (dt == 0)
		dt = g_time->GetDelta();
	_modelAnimationInstance->Update(dt);
}


void Actor::Render()
{
	//--------------------rigidBody----------
	if (_rigidBody)
	{
		g_physics->UpdateRigidBody(_rigidBody->GetImp(), _trans);
	}

	//--------------------render-------------
	assert(_idModel < g_vk->GetMulModelSize());
	std::vector<Model*>& mul_model = g_vk->GetMulModel(_idModel);

	//ub骨骼id
	size_t id_bone = _modelAnimationInstance ? _modelAnimationInstance->_id : -1;

	{
		size_t id = g_vk->GetPushConstantNext();
		VK::PushConstantData* p = g_vk->GetPushConstant(id);
		if (p == nullptr)
		{
			log_warn0("Actor绘制数量过多，多余的将不会绘制！");
			return;
		}
		p->_model = _trans->GetMatrixToWorld();

		if (_color)
		{
			p->_color = *_color;
		}
		else
			p->_color = { 1.0f, 1.0f, 1.0f, 1.0f };

		for (auto& iter : mul_model)
			iter->_mulNode.push_back({ id, id_bone });

		if(id_bone != -1)
			g_vk->UpdateUboBone(id_bone, _modelAnimationInstance->_finalTrans);
		return;
	}
}


size_t Actor::GetAniSize()
{
	if (!_modelAnimationInstance)
		return 0;
	ModelData* bone_data = _modelAnimationInstance->_skinndeData;
	return bone_data->_allAnimation.size();
}

std::string Actor::GetAniName(size_t i)
{
	if (_no_bone_animation())
		return {};
	ModelData* bone_data = _modelAnimationInstance->_skinndeData;
	if (i >= bone_data->_allAnimation.size())
	{
		log_warn("动画下标越界：{}/{}", i, bone_data->_allAnimation.size());
		return {};
	}
	return bone_data->_allAnimation[i]._name;
}
void Actor::SwitchAni(std::string_view name)
{
	if (_no_bone_animation())
		return;
	//_modelAnimationInstance->Set(name, -1.0f);
}

std::string Actor::GetAniCurrent()
{
	if (_no_bone_animation())
		return {};
	return _modelAnimationInstance->_clipName;
}

void Actor::CreateRigidBody()
{
	assert(!_rigidBody);
	_rigidBody = g_physics->CreateRigidBodyDefault(_trans);
}

Actor::~Actor()
{
	delete _rigidBody;
	delete _modelAnimationInstance;
	delete _trans;
}

bool Actor::_no_bone_animation()
{
	if (!_modelAnimationInstance)
	{
		log_err0("角色不存在骨骼动画！");
		return true;
	}
	return false;
}
}

#endif