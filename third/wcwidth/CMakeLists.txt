cmake_minimum_required (VERSION 3.12)

project(wcwidth)

add_library (wcwidth STATIC "wcwidth.h" "wcwidth.c")

target_include_directories(wcwidth PUBLIC ${PROJECT_SOURCE_DIR})

install(TARGETS wcwidth
	ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/lib)