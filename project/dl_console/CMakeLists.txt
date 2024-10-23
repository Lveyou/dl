cmake_minimum_required (VERSION 3.12)
project ("dl_console")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

# dl目录
message(${CMAKE_SOURCE_DIR})
# dlconsole 目录
message(${PROJECT_SOURCE_DIR})

# 添加源、设置可执行文件
aux_source_directory(${PROJECT_SOURCE_DIR} SRC_LIST_TEST)

# 安卓为动态链接库
if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
add_executable (${PROJECT_NAME} ${SRC_LIST_TEST})
else()
add_library (${PROJECT_NAME} SHARED ${SRC_LIST_TEST})
endif()

if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)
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

# 资源文件夹
set(DL_PATH_RES ${CMAKE_SOURCE_DIR}/res)
# vld资源文件夹
if(CMAKE_CL_64)
    set(DL_PATH_VLD ${CMAKE_SOURCE_DIR}/third/vld/bin/Win64)
else()
    set(DL_PATH_VLD ${CMAKE_SOURCE_DIR}/third/vld/bin/Win32)
endif()

# 目标文件夹
set(DL_PATH_TEST ${CMAKE_BINARY_DIR}/project/dl_console/${CMAKE_CONFIGURATION_TYPES})

# 复制文件
add_custom_command(TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${DL_PATH_RES} ${DL_PATH_TEST})
if (CMAKE_BUILD_TYPE MATCHES "Debug")
add_custom_command(TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${DL_PATH_VLD} ${DL_PATH_TEST})
add_custom_command(TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/third/vld/vld.ini ${DL_PATH_TEST})
endif()

    
install(TARGETS dl_console
    ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/bin)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/res/ DESTINATION bin)