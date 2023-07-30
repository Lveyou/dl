/**
* @file		dl_rigid_body.h
* @brief	3d刚体
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-28
*
* @note		
*/
#pragma once


namespace dl
{
class RigidBodyImp;

//! 刚体
class RigidBody
{
public:
	RigidBody();
	~RigidBody();

	RigidBodyImp* GetImp() { return _imp; }
private:
	RigidBodyImp* _imp;
};

}
