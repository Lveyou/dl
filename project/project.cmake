add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

# 设置处理
if (USE_RENDER)
    if (DL_DISABLE_RENDER)
	    message(SEND_ERROR ${PROJECT_NAME}"必须启动绘图系统，将会编译失败（DL_DISABLE_RENDER）！")
    endif()
endif()
if (NOT DEFINED USE_CONSOLE)
    set(USE_CONSOLE true)
endif()

# 项目路径
message("项目路径：" ${PROJECT_SOURCE_DIR})
message("代码路径：" ${PATH_SRC})
message("资源路径：" ${PATH_RES})
message("输出路径：" ${PROJECT_BINARY_DIR})

# 添加源、设置可执行文件
aux_source_directory(${PATH_SRC} SRC_LIST)
list(LENGTH SRC_LIST SRC_LIST_NUM)
message("源文件数：" ${SRC_LIST_NUM})
#foreach(var ${SRC_LIST})
#    message("${var}")
#endforeach()

# 目标文件夹
set(PATH_OUT ${PROJECT_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PATH_OUT})

# 安卓为动态链接库
if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
    if(USE_CONSOLE)
	    add_compile_definitions(DL_USE_CONSOLE)
        add_executable (${PROJECT_NAME} ${SRC_LIST})
    else()
        add_executable (${PROJECT_NAME} WIN32 ${SRC_LIST})
    endif()
else()
    add_library (${PROJECT_NAME} SHARED ${SRC_LIST})
endif()

if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
endif()

# dl库
include_directories(${CMAKE_SOURCE_DIR}/dl)
target_link_libraries(${PROJECT_NAME} dl)

# fmt
include_directories(${CMAKE_SOURCE_DIR}/third/fmt/include)
# json
include_directories(${CMAKE_SOURCE_DIR}/third/json)
# tinyxml2
include_directories(${CMAKE_SOURCE_DIR}/third/tinyxml2)
# asio
include_directories(${CMAKE_SOURCE_DIR}/third/asio/include)
# angelscript
include_directories(${CMAKE_SOURCE_DIR}/third/angelscript/angelscript/include)
# lua
include_directories(${CMAKE_SOURCE_DIR}/third/lua)
# lua bridge
include_directories(${CMAKE_SOURCE_DIR}/third/LuaBridge3/Source)
# infoware
include_directories(${CMAKE_SOURCE_DIR}/third/infoware/include)
# simd
include_directories(${CMAKE_SOURCE_DIR}/third/simde)
# magic enmu
include_directories(${CMAKE_SOURCE_DIR}/third/magic_enum/include)


# dl资源文件夹
set(DL_PATH_RES ${CMAKE_SOURCE_DIR}/res)
# vld资源文件夹
if(CMAKE_CL_64)
    set(DL_PATH_VLD ${CMAKE_SOURCE_DIR}/third/vld/bin/Win64)
else()
    set(DL_PATH_VLD ${CMAKE_SOURCE_DIR}/third/vld/bin/Win32)
endif()



## 复制资源
#add_custom_command(TARGET ${PROJECT_NAME}
#    PRE_BUILD
#    COMMAND ${CMAKE_COMMAND} -E remove_directory ${PATH_OUT}
#    COMMENT "清理资源完成")
#add_custom_command(TARGET ${PROJECT_NAME}
#    POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory ${PATH_RES} ${PATH_OUT}
#    COMMENT "复制资源完成")

# 资源软链接
if (CMAKE_SYSTEM_NAME MATCHES "Windows")
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${PATH_OUT}
        COMMAND cmd /c ${CMAKE_SOURCE_DIR}/project/copy_res.bat ${PATH_RES} ${PATH_OUT}
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/project/template.gitignore ${PATH_OUT}/.gitignore)
elseif(CMAKE_SYSTEM_NAME MATCHES "Android")
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${PATH_OUT}
        #COMMAND cmd /c ${CMAKE_SOURCE_DIR}/project/copy_res.bat ${PATH_RES} ${PATH_OUT}
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/project/template.gitignore ${PATH_OUT}/.gitignore)
elseif(CMAKE_SYSTEM_NAME MATCHES "Linux")
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${PATH_OUT}
        COMMAND bash ${CMAKE_SOURCE_DIR}/project/copy_res.sh ${PATH_RES} ${PATH_OUT}
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/project/template.gitignore ${PATH_OUT}/.gitignore)
elseif(CMAKE_SYSTEM_NAME MATCHES "Darwin")
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${PATH_OUT}
        COMMAND bash ${CMAKE_SOURCE_DIR}/project/copy_res.sh ${PATH_RES} ${PATH_OUT}
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/project/template.gitignore ${PATH_OUT}/.gitignore)
endif()


# 复制dl必要资源
if (USE_RENDER)
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${DL_PATH_RES}/dl ${PATH_OUT}/dl)
endif()
# 复制vld
if (CMAKE_BUILD_TYPE MATCHES "Debug")
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${DL_PATH_VLD} ${PATH_OUT})
    add_custom_command(TARGET ${PROJECT_NAME}
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/third/vld/vld.ini ${PATH_OUT})
endif()


install(DIRECTORY ${PATH_RES}/ DESTINATION bin/${PROJECT_NAME})
 if (USE_RENDER)
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/res/dl DESTINATION bin/${PROJECT_NAME})
endif()
if (CMAKE_BUILD_TYPE MATCHES "Debug")
    install(DIRECTORY ${DL_PATH_VLD}/ DESTINATION bin/${PROJECT_NAME})
    install(FILES ${CMAKE_SOURCE_DIR}/third/vld/vld.ini DESTINATION bin/${PROJECT_NAME})
endif()

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/bin/${PROJECT_NAME})