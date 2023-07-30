#include "dl_rigid_body.h"

#include "dl_physics.h"

namespace dl
{

RigidBody::RigidBody()
{
	_imp = new RigidBodyImp;
}

RigidBody::~RigidBody()
{
	delete _imp;
}

}