module;
#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#include "DND.h"
module DND.ModelObject;

import DND.Std;
import DND.String;
import DND.ModelLoader;

namespace dnd
{

std::vector<ModelObject*> ModelObject::Create(string_view path_name, string_view res_name)
{
	vector<ModelObject*> ret = g_modelLoader->Load(path_name, res_name);
	if (ret.empty())
	{
		debug_err(format("模型加载失败：{}", path_name));
		return {};
	}
	return ret;
}

}