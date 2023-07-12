/**
* @file		dl_model_loader.ixx
* @brief	模型加载器
*
*
* @version	1.0
* @author	lveyou
* @date		22-09-02
*
* @note		由于Assimp库过于庞大，我们只在windows平台使用动态链接库
* @note		Assimp默认为右手坐标系（+X 指向右侧，+Y 指向上方，+Z 指向屏幕外朝向观看者）
* @note		逆时针顶点绕序为正面
* @note		行优先矩阵
* @note		以上为旧注释，将来只支持gltf
*/
#pragma once


namespace dl
{
class ModelLoader
{

public:
private:
};

ModelLoader* g_modelLoader;

}
