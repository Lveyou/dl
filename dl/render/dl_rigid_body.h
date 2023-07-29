/**
* @file		DND.RigidBody.ixx
* @brief	3d刚体
*
*
* @version	1.0
* @author	lveyou
* @date		22-10-28
*
* @note		
*/
export module DND.RigidBody;

import DND.Std;
import DND.Type;
import DND.Math;

export namespace dnd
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
