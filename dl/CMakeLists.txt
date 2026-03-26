cmake_minimum_required (VERSION 3.5)
project ("dl")
#add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
#add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")

# 设置处理
if (DL_DISABLE_RENDER)
	add_compile_definitions(DL_DISABLE_RENDER)
endif()
if (DL_DISABLE_AUDIO)
	add_compile_definitions(DL_DISABLE_AUDIO)
endif()
if (DL_DISABLE_OPENSSL)
	add_compile_definitions(DL_DISABLE_OPENSSL)
endif()
if (DL_DISABLE_CURL)
	add_compile_definitions(DL_DISABLE_CURL)
endif()

# 禁用windows min max宏（兼容性起见，还是不禁用）
# add_definitions(-DNOMINMAX)
# 关闭windows相关警告
add_definitions(-D_CRT_SECURE_NO_WARNINGS)
# windows
add_definitions(-D_WIN32_WINNT=0x0601)

# dl源文件
#FILE(GLOB_RECURSE SRC_LIST CONFIGURE_DEPENDS "*.cpp" "*.h")
aux_source_directory(${CMAKE_SOURCE_DIR}/dl SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/base SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/io SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/math SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/memory SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/render SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/vk SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/ui SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/misc SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/script SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/system SRC_LIST)
aux_source_directory(${CMAKE_SOURCE_DIR}/dl/tool SRC_LIST)

# 第三方库源文件
list(APPEND SRC_LIST ${CMAKE_SOURCE_DIR}/third/qrcodegen/qrcodegen.cpp)
list(APPEND SRC_LIST ${CMAKE_SOURCE_DIR}/third/tinyxml2/tinyxml2.cpp)
list(APPEND SRC_LIST ${CMAKE_SOURCE_DIR}/third/sqlite/sqlite3.c)

foreach(var ${SRC_LIST})
    message("${var}")
endforeach()
add_library (${PROJECT_NAME} ${SRC_LIST})

if (CMAKE_SYSTEM_NAME MATCHES "Windows")
	set_target_properties(${PROJECT_NAME} PROPERTIES COMPILE_FLAGS "/EHsc")
	#target_compile_options(${PROJECT_NAME} PRIVATE "/Qvec-report:2")
	#target_compile_options(${PROJECT_NAME} PRIVATE "/arch:AVX")
endif()


# 自包含头文件
include_directories(${CMAKE_SOURCE_DIR}/dl)
# linux 无法识别上面的头文件目录

if (CMAKE_SYSTEM_NAME MATCHES "Windows")
#set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 23)
endif()

if (CMAKE_SYSTEM_NAME MATCHES "Windows")
# vld
	include_directories(${CMAKE_SOURCE_DIR}/third/vld/include)
	if(CMAKE_CL_64)
	target_link_libraries(${PROJECT_NAME} PRIVATE
		${CMAKE_SOURCE_DIR}/third/vld/lib/Win64/vld.lib)
	else()
	target_link_libraries(${PROJECT_NAME} PRIVATE
		${CMAKE_SOURCE_DIR}/third/vld/lib/Win32/vld.lib)
	endif()
endif()

# lz4
target_link_libraries(${PROJECT_NAME} PRIVATE lz4)
# fmt
target_link_libraries(${PROJECT_NAME} PRIVATE fmt)
# json
include_directories(${CMAKE_SOURCE_DIR}/third/json)
# lunasvg
target_link_libraries(${PROJECT_NAME} PRIVATE lunasvg)
if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
# libwebp
target_link_libraries(${PROJECT_NAME} PRIVATE webp)
endif()
# OpenXLSX
target_link_libraries(${PROJECT_NAME} PRIVATE OpenXLSX::OpenXLSX)
# tinyxml2
include_directories(${CMAKE_SOURCE_DIR}/third/tinyxml2)
# zlib
target_link_libraries(${PROJECT_NAME} PRIVATE zlibstatic)

#---------------------------render----------------------------
if (NOT DL_DISABLE_RENDER)
	# glfw
	if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
	target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
	endif()
	
	# vulkan
	if (DL_VULKAN_DIR MATCHES "AUTO")
		find_package(Vulkan REQUIRED)
		include_directories(${Vulkan_INCLUDE_DIRS})
		target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES})
	else()
		if(CMAKE_CL_64)
			include_directories(${DL_VULKAN_DIR}/Include)
			target_link_libraries(${PROJECT_NAME} PRIVATE ${DL_VULKAN_DIR}/Lib/vulkan-1.lib)
		else()
			include_directories(${DL_VULKAN_DIR}/Include)
			target_link_libraries(${PROJECT_NAME} PRIVATE ${DL_VULKAN_DIR}/Lib32/vulkan-1.lib)
		endif()
	endif()
endif()


# stb_image
include_directories(${CMAKE_SOURCE_DIR}/third/stb_image)
# qrcodegen
include_directories(${CMAKE_SOURCE_DIR}/third/qrcodegen)
# iconv
if (CMAKE_SYSTEM_NAME MATCHES "Windows")

include_directories(${CMAKE_SOURCE_DIR}/third/libiconv/include)
if(CMAKE_CL_64)
target_link_libraries(${PROJECT_NAME} PRIVATE
${CMAKE_SOURCE_DIR}/third/libiconv/lib/Win64/libiconvStatic.lib)
else()
target_link_libraries(${PROJECT_NAME} PRIVATE
${CMAKE_SOURCE_DIR}/third/libiconv/lib/Win32/libiconvStatic.lib)
endif()

elseif(CMAKE_SYSTEM_NAME MATCHES "Android")
#include_directories(${CMAKE_SOURCE_DIR}/third/libiconv/include)
#target_link_libraries(${PROJECT_NAME} PRIVATE Libiconv)
elseif(CMAKE_SYSTEM_NAME MATCHES "Darwin")
# 查找 iconv 库（兼容系统/新版）
find_library(ICONV_LIBRARY NAMES iconv libiconv)
target_link_libraries(${PROJECT_NAME} PRIVATE ${ICONV_LIBRARY})
endif()

if (NOT DL_DISABLE_RENDER)
	# freetype
	target_link_libraries(${PROJECT_NAME} PRIVATE freetype)
endif()

#---------------------------audio----------------------------
if (NOT DL_DISABLE_AUDIO)
	# ogg
	target_link_libraries(${PROJECT_NAME} PRIVATE ogg)
	target_link_libraries(${PROJECT_NAME} PRIVATE vorbis)
	target_link_libraries(${PROJECT_NAME} PRIVATE vorbisfile)
	# flac
	target_link_libraries(${PROJECT_NAME} PRIVATE FLAC++)
	# mp3
	include_directories(${CMAKE_SOURCE_DIR}/third/minimp3)
	# openal
	if (NOT CMAKE_SYSTEM_NAME MATCHES "Linux")
		target_link_libraries(${PROJECT_NAME} PRIVATE OpenAL)
	else()
		find_package(OpenAL REQUIRED)
		target_link_libraries(${PROJECT_NAME} PRIVATE OpenAL)
	endif()
endif()
#rtmidi
if (NOT CMAKE_SYSTEM_NAME MATCHES "Android")
target_link_libraries(${PROJECT_NAME} PRIVATE rtmidi)
endif()

# ode
if (CMAKE_SYSTEM_NAME MATCHES "Windows")
target_link_libraries(${PROJECT_NAME} PRIVATE ODE)
endif()

# angelscript
include_directories(${CMAKE_SOURCE_DIR}/third/angelscript/add_on)
target_link_libraries(${PROJECT_NAME} PRIVATE angelscript)
# lua
target_link_libraries(${PROJECT_NAME} PRIVATE lua)
# lua bridge
target_link_libraries(${PROJECT_NAME} PRIVATE LuaBridge)
# infoware
if (CMAKE_SYSTEM_NAME MATCHES "Windows"
OR CMAKE_SYSTEM_NAME MATCHES "Linux")
	target_link_libraries(${PROJECT_NAME} PRIVATE infoware)
endif()
# wcwidth
target_link_libraries(${PROJECT_NAME} PRIVATE wcwidth)
# simde
target_link_libraries(${PROJECT_NAME} PRIVATE simde)
# magic enmu
include_directories(${CMAKE_SOURCE_DIR}/third/magic_enum/include)
# cpp-subprocess
target_link_libraries(${PROJECT_NAME} PRIVATE cpp-subprocess::subprocess)

# curl
if (NOT DL_DISABLE_CURL)
	if (CMAKE_SYSTEM_NAME MATCHES "Windows")
		include_directories(${CMAKE_SOURCE_DIR}/third/curl/include)
		if(CMAKE_CL_64)
			if (DL_USE_MT)
				target_link_libraries(${PROJECT_NAME} PRIVATE
				${CMAKE_SOURCE_DIR}/third/curl/x64/libcurl.lib Wldap32.lib)
			else()
				target_link_libraries(${PROJECT_NAME} PRIVATE
				${CMAKE_SOURCE_DIR}/third/curl/x64/libcurl.lib Wldap32.lib)
			endif()
		else()
			if (DL_USE_MT)
				target_link_libraries(${PROJECT_NAME} PRIVATE
				${CMAKE_SOURCE_DIR}/third/curl/x86/libcurl.lib Wldap32.lib)
			else()
				target_link_libraries(${PROJECT_NAME} PRIVATE
				${CMAKE_SOURCE_DIR}/third/curl/x86/libcurl.lib Wldap32.lib)
			endif()
		endif()
	else()
		find_package(CURL REQUIRED)
		target_link_libraries(${PROJECT_NAME} PRIVATE curl)
	endif()
	add_definitions(-DCURL_STATICLIB)
endif()

# openssl
if (CMAKE_SYSTEM_NAME MATCHES "Windows")
	include_directories(${CMAKE_SOURCE_DIR}/third/openssl/include)
	if(CMAKE_CL_64)
		if (DL_USE_MT)
			target_link_libraries(${PROJECT_NAME} PRIVATE
			${CMAKE_SOURCE_DIR}/third/openssl/x64/MT/libcrypto_static.lib
			${CMAKE_SOURCE_DIR}/third/openssl/x64/MT/libssl_static.lib
			Crypt32.lib)
		else()
			target_link_libraries(${PROJECT_NAME} PRIVATE
			${CMAKE_SOURCE_DIR}/third/openssl/x64/MD/libcrypto_static.lib
			${CMAKE_SOURCE_DIR}/third/openssl/x64/MD/libssl_static.lib
			Crypt32.lib)
		endif()
	else()
		if (DL_USE_MT)
			target_link_libraries(${PROJECT_NAME} PRIVATE
			${CMAKE_SOURCE_DIR}/third/openssl/x86/MT/libcrypto_static.lib
			${CMAKE_SOURCE_DIR}/third/openssl/x86/MT/libssl_static.lib
			Crypt32.lib)
		else()
			target_link_libraries(${PROJECT_NAME} PRIVATE
			${CMAKE_SOURCE_DIR}/third/openssl/x86/MD/libcrypto_static.lib
			${CMAKE_SOURCE_DIR}/third/openssl/x86/MD/libssl_static.lib
			Crypt32.lib)
		endif()
	endif()
elseif (CMAKE_SYSTEM_NAME MATCHES "Linux" OR CMAKE_SYSTEM_NAME MATCHES "Darwin")
	find_package(OpenSSL REQUIRED)	
	# 链接 libcrypto
	target_include_directories(${PROJECT_NAME} PRIVATE ${OPENSSL_INCLUDE_DIR})
	target_link_libraries(${PROJECT_NAME} PRIVATE ${OPENSSL_CRYPTO_LIBRARY})  # 显式链接 libcrypto
endif()
if (APPLE)
    # Apple Silicon
    set(OPENSSL_ROOT_DIR "/opt/homebrew/opt/openssl@3")
    # Intel Mac 替换为：set(OPENSSL_ROOT_DIR "/usr/local/opt/openssl@3")
    
    # 添加头文件路径
    include_directories(${OPENSSL_ROOT_DIR}/include)
    # 添加库路径
    link_directories(${OPENSSL_ROOT_DIR}/lib)
endif()
# asio
include_directories(${CMAKE_SOURCE_DIR}/third/asio/include)
# sqlite
include_directories(${CMAKE_SOURCE_DIR}/third/sqlite)

# tinyobjloader
include_directories(${CMAKE_SOURCE_DIR}/third/tinyobjloader)
# tinygltf
include_directories(${CMAKE_SOURCE_DIR}/third/tinygltf)

# 安卓必要库
if (CMAKE_SYSTEM_NAME MATCHES "Android")
	find_package(game-activity REQUIRED CONFIG)
	target_link_libraries(${PROJECT_NAME} PUBLIC log android
			game-activity::game-activity_static)
	# 解决 UnsatisfiedLinkError 问题
	set(CMAKE_SHARED_LINKER_FLAGS
			"${CMAKE_SHARED_LINKER_FLAGS} -u \
		Java_com_google_androidgamesdk_GameActivity_initializeNativeCode")
endif()

# 安装（方便修改，可以直接使用头文件）
#FILE(GLOB INCLUDE_LIST "*.h")
#FILE(GLOB INCLUDE_LIST_BASE "base/*.h")
#FILE(GLOB INCLUDE_LIST_IO "io/*.h")
#FILE(GLOB INCLUDE_LIST_MATH "math/*.h")
#FILE(GLOB INCLUDE_LIST_MEMORY "memory/*.h")
#FILE(GLOB INCLUDE_LIST_RENDER "render/*.h")
#FILE(GLOB INCLUDE_LIST_UI "ui/*.h")
#FILE(GLOB INCLUDE_LIST_MISC "misc/*.h")
#FILE(GLOB INCLUDE_LIST_SCRIPT "script/*.h")
#FILE(GLOB INCLUDE_LIST_SYSTEM "system/*.h")
#FILE(GLOB INCLUDE_LIST_TOOL "tool/*.h")
#
#install(FILES ${INCLUDE_LIST} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl)
#install(FILES ${INCLUDE_LIST_BASE} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/base)
#install(FILES ${INCLUDE_LIST_IO} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/io)
#install(FILES ${INCLUDE_LIST_MATH} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/math)
#install(FILES ${INCLUDE_LIST_MEMORY} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/memory)
#install(FILES ${INCLUDE_LIST_RENDER} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/render)
#install(FILES ${INCLUDE_LIST_UI} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/ui)
#install(FILES ${INCLUDE_LIST_MISC} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/misc)
#install(FILES ${INCLUDE_LIST_SCRIPT} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/script)
#install(FILES ${INCLUDE_LIST_SYSTEM} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/system)
#install(FILES ${INCLUDE_LIST_TOOL} DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/tool)
install(DIRECTORY "./"
	DESTINATION ${CMAKE_INSTALL_PREFIX}/include/dl/
	FILES_MATCHING PATTERN "*.h")

install(FILES ${CMAKE_SOURCE_DIR}/third/json/json.hpp DESTINATION ${CMAKE_INSTALL_PREFIX}/include/)
install(FILES ${CMAKE_SOURCE_DIR}/third/tinyxml2/tinyxml2.h DESTINATION ${CMAKE_INSTALL_PREFIX}/include/)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/third/asio/include/
	DESTINATION ${CMAKE_INSTALL_PREFIX}/include/
	FILES_MATCHING PATTERN "*.hpp" PATTERN "*.ipp")

# 复制

if(CMAKE_CL_64)
install(FILES ${CMAKE_SOURCE_DIR}/third/vld/lib/Win64/vld.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
install(FILES ${CMAKE_SOURCE_DIR}/third/libiconv/lib/Win64/libiconvStatic.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/../third/glfw/src/glfw3.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	if (DL_USE_MT)
		install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x64/MT/libcrypto_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
		install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x64/MT/libssl_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	else()
		install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x64/MD/libcrypto_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
		install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x64/MD/libssl_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
		endif()
install(FILES ${CMAKE_SOURCE_DIR}/third/curl/x64/libcurl.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
else()
install(FILES ${CMAKE_SOURCE_DIR}/third/vld/lib/Win32/vld.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
install(FILES ${CMAKE_SOURCE_DIR}/third/libiconv/lib/Win32/libiconvStatic.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/../third/glfw/src/glfw3.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	if (DL_USE_MT)
	install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x86/MT/libcrypto_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x86/MT/libssl_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	else()
	install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x86/MD/libcrypto_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	install(FILES ${CMAKE_SOURCE_DIR}/third/openssl/x86/MD/libssl_static.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
	endif()
install(FILES ${CMAKE_SOURCE_DIR}/third/curl/x86/libcurl.lib DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/)
endif()

install(TARGETS dl
	ARCHIVE DESTINATION ${CMAKE_INSTALL_PREFIX}/lib)