cmake_minimum_required (VERSION 3.12)
project ("dl")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")

# 禁用windows min max宏
add_definitions(-DNOMINMAX)

# 将源代码添加到此项目的可执行文件。
aux_source_directory(${CMAKE_SOURCE_DIR}/dl SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/base SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/io SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/math SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/memory SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/render SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/vk SRC_LIST)
add_library (${PROJECT_NAME} ${SRC_LIST})

# 自包含头文件
include_directories(${CMAKE_SOURCE_DIR}/dl)
# linux 无法识别上面的头文件目录

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)

# lz4
target_link_libraries(${PROJECT_NAME} PRIVATE lz4)
# fmt
target_link_libraries(${PROJECT_NAME} PRIVATE fmt)
# json
include_directories(${CMAKE_SOURCE_DIR}/third/json)
# glfw
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
# vulkan
find_package(Vulkan REQUIRED)
include_directories(${Vulkan_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES})
# stb_image
include_directories(${CMAKE_SOURCE_DIR}/third/stb_image)
# iconv
if (CMAKE_HOST_WIN32)
include_directories(${CMAKE_SOURCE_DIR}/third/libiconv/include)
target_link_libraries(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/third/libiconv/lib/libiconvStaticD.lib)
endif()
# freetype
target_link_libraries(${PROJECT_NAME} PRIVATE freetype)
# openal
if (CMAKE_HOST_WIN32)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenAL)
endif()
# bullet3
# 3实际上没有教程，似乎已经弃坑（这里使用2的版本）
# https://github.com/bulletphysics/bullet3/issues/4002
include_directories(${CMAKE_SOURCE_DIR}/third/bullet3/src)
target_link_libraries(${PROJECT_NAME} PRIVATE LinearMath)
target_link_libraries(${PROJECT_NAME} PRIVATE BulletCollision)
target_link_libraries(${PROJECT_NAME} PRIVATE BulletDynamics)
