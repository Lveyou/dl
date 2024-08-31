@echo off
@rem 查找vs安装位置

vswhere.exe -latest -prerelease -property installationPath >temp.txt
set/p PATH_VS_ROOT=<temp.txt
del temp.txt

set PATH_VCVARS=%PATH_VS_ROOT%\VC\Auxiliary\Build\vcvarsall.bat
echo vs编译脚本位置：%PATH_VCVARS%

@REM 开始编译
set CMAKE_X86 = cmake -G "Ninja" -DCMAKE_BUILD_TYPE=RELEASE -DTARGET_PROCESSOR=x86 ..\
%CMAKE_X86% %PATH_VCVARS% x64

 


pause