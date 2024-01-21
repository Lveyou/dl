cmake_minimum_required (VERSION 3.12)

project(lz4)

add_library (lz4 STATIC "lz4.h" "lz4.c")

target_include_directories(lz4 PUBLIC ${PROJECT_SOURCE_DIR})

install(TARGETS lz4
	ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/lib)