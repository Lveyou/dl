set "PATH_RES=%1%"
set "PATH_OUT=%2%"

set "PATH_RES=%PATH_RES:/=\%"
set "PATH_OUT=%PATH_OUT:/=\%"

echo 进行资源软链接，失败请以管理员模式启动ide
mklink /d %PATH_OUT% %PATH_RES%

::xcopy %PATH_RES% %PATH_OUT% /e /i /y