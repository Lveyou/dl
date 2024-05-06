#include "render/dl_model_object.h"

#ifndef DL_DISABLE_RENDER

#include "io/dl_log.h"
#include "dl_model_loader.h"

namespace dl
{

std::vector<ModelObject*> ModelObject::Create(std::string_view path_name, std::string_view res_name)
{
	std::vector<ModelObject*> ret = g_modelLoader->Load(path_name, res_name);
	if (ret.empty())
	{
		log_err("模型加载失败：{}", path_name);
		return {};
	}
	return ret;
}

}

#endif