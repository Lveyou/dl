cmake_minimum_required (VERSION 3.12)
project ("dltest")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")

# dl目录
message(${CMAKE_SOURCE_DIR})
# dltest 目录
message(${PROJECT_SOURCE_DIR})

# 添加源、设置可执行文件
aux_source_directory(${PROJECT_SOURCE_DIR} SRC_LIST_TEST)
add_executable (${PROJECT_NAME} ${SRC_LIST_TEST})

# 自头文件
#include_directories(${PROJECT_SOURCE_DIR}/dl)
#link_directories(${PROJECT_BINARY_DIR}/dl)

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

# 资源文件夹
set(DL_RES_PATH ${CMAKE_SOURCE_DIR}/res)
# 目标文件夹
set(DL_TEST_PATH ${CMAKE_BINARY_DIR}/dltest/${CMAKE_CONFIGURATION_TYPES})

# 复制文件
add_custom_command(TARGET ${PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${DL_RES_PATH} ${DL_TEST_PATH})

    
install(TARGETS dltest
    ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/bin)

install(DIRECTORY ../res/ DESTINATION bin)