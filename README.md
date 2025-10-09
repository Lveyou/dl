# dl

## 介绍
这是一个基于C++的绘图库，利用Vulkan图形API进行高性能渲染。

## 软件架构
该库是基于Vulkan的绘图框架，适用于开发2D和3D图形应用。

## 支持平台

| Windows 10 | Ubuntu 22.04 | Android | IOS  |
|---------|------|---------|------|
|OK  | OK     | TODO    | TODO |

## 示例截图
2D绘图性能测试

![2D绘图性能测试](document/测试截图/同屏10万精灵40帧（GTX3060）.png)

## 注意事项
:heavy_exclamation_mark: 拉取仓库时，请勿勾选拉取子模块

:heavy_exclamation_mark: 本项目暂无发布版本，非商业化项目，欢迎志同道合的朋友加入

## 安装教程

### Windows
1. 安装 Visual Studio 2022（需包含C++开发环境和CMake工具）
2. 安装 Vulkan SDK：https://vulkan.lunarg.com/sdk/home
3. 使用 Visual Studio 打开项目文件夹，选择根目录下的CMakeLists.txt
4. 在上方选择 A.Windows x64 Debug，然后编译执行dl_test.exe
5. 或者使用Visual Studio打开build/windows/dl.sln进行编译执行（该方式尚未完善）

### Linux
1. 下载并安装 VSCode：https://code.visualstudio.com/#alt-downloads
2. 安装VSCode、Git、Vulkan SDK、GLFW等环境

```bash
// 为了提高下载速度，请先在“软件和更新”中设置国内镜像
sudo apt update
//---------------------安装 vscode-----------------------
//1.官网下载安装
sudo dpkg -i *.deb    // 切换到vscode安装包目录安装
//2.商店搜索安装
//---------------------安装 cmake、clang等--------------------------
sudo apt install cmake
sudo apt install clang
sudo apt install xorg-dev
//---------------------安装 vulkan-sdk-------------------
wget -qO- https://packages.lunarg.com/lunarg-signing-key-pub.asc | sudo tee /etc/apt/trusted.gpg.d/lunarg.asc
sudo wget -qO /etc/apt/sources.list.d/lunarg-vulkan-1.3.268-jammy.list https://packages.lunarg.com/vulkan/1.3.268/lunarg-vulkan-1.3.268-jammy.list
sudo apt update
sudo apt install vulkan-sdk
```

3. 打开项目文件夹，选择根目录下的CMakeLists.txt生成构建文件
4. 安装VSCode相关插件，如CMake、C++等
5. 在下方选择 B.Linux Clang 编译执行dl_test

### Android
1. 安装 Android Studio
2. 安装 Vulkan SDK：https://vulkan.lunarg.com/sdk/home
3. 使用 Android Studio 打开 build/android 目录进行编译执行（该方式尚未完善）

## 使用说明
编译并运行dl_test以查看测试程序。

## 参与贡献
QQ群：512001256