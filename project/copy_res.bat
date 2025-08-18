set "PATH_RES=%1%"
set "PATH_OUT=%2%"

set "PATH_RES=%PATH_RES:/=\%"
set "PATH_OUT=%PATH_OUT:/=\%"

mklink /d %PATH_OUT% %PATH_RES%

::xcopy %PATH_RES% %PATH_OUT% /e /i /y