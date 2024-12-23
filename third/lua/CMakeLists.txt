cmake_minimum_required (VERSION 3.12)

project(lua)

aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR} SRC_LIST)
add_library (lua STATIC ${SRC_LIST})

target_include_directories(lua PUBLIC ${PROJECT_SOURCE_DIR})

install(TARGETS lua
	ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/lib)