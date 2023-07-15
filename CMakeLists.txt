cmake_minimum_required (VERSION 3.12)

project ("dl")

add_subdirectory ("third/lz4")
add_subdirectory ("third/fmt")
add_subdirectory ("third/glfw")
add_subdirectory ("dl")
add_subdirectory ("dltest")
