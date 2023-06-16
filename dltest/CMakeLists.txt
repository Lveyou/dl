cmake_minimum_required (VERSION 3.12)

add_compile_options("/utf-8")

# 将源代码添加到此项目的可执行文件。
aux_source_directory(${PROJECT_SOURCE_DIR}/dltest/ SRC_LIST)
add_executable (dltest ${SRC_LIST})

include_directories(${PROJECT_SOURCE_DIR}/dl)


set_property(TARGET dltest PROPERTY CXX_STANDARD 20)

