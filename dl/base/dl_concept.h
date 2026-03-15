/**
* @file		dl_concept.h
* @brief	用于模板限定，更好的报错信息
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-12
*
* @note		
*/
#pragma once

#include "system/dl_platform.h"

#include <type_traits>
#include <concepts>

namespace dl
{
#if 1//(DL_PLATFORM != DL_PLATFORM_ANDROID)
//标准库为小写下划线命名，我们使用大写开头
template<typename T>
concept PopFrontAble = requires(T x) { x.pop_front(); };

template<typename T>
concept IsUnsigned = std::is_unsigned<T>::value;

template<typename T>
concept IsSigned = std::is_signed<T>::value;

template<typename T>
concept IsInteger = std::is_integral<T>::value;

template<typename T>
concept IsReal = std::is_floating_point<T>::value;

//标准布局
template<typename T>
concept IsStandardLayout = std::is_standard_layout<T>::value;

//平凡类型，比is_standard_layout严格
template<typename T>
concept IsTrivial = std::is_trivial<T>::value;

//标准布局 与 平凡类型 的组合
template<typename T>
concept IsPod = std::is_trivial_v<T> && std::is_standard_layout_v<T>;

template<typename T>
concept IsNotPod = !std::is_trivial_v<T> || !std::is_standard_layout_v<T>;

//! 平凡可复制 唯一可以使用std::memcpy和fstream::write/read的类型
template<typename T>
concept IsCopyable = std::is_trivially_copyable<T>::value;

//! 是内置数据类型
template<typename T>
concept IsBase = std::is_fundamental<T>::value;

//! 是指针类型
template<typename T>
concept IsPointer = std::is_pointer<T>::value;

//! 是枚举类型
template<typename T>
concept IsEnum = std::is_enum<T>::value;
#else
#define PopFrontAble typename
#define IsUnsigned typename
#define IsSigned typename
#define IsInteger typename
#define IsReal typename
#define IsStandardLayout typename
#define IsTrivial typename
#define IsPod typename
#define IsNotPod typename
#define IsCopyable typename
#define IsBase typename
#define IsPointer typename
#define IsEnum typename
#endif

}
/**
* @file		dl_concept.h
* @brief	用于模板限定，更好的报错信息
*
*
* @version	1.0
* @author	lveyou
* @date		21-08-12
*
* @note		
*/
#pragma once

#include "system/dl_platform.h"


#include <concepts>

namespace dl
{
#if ((DL_PLATFORM != DL_PLATFORM_ANDROID) && (DL_PLATFORM != DL_PLATFORM_APPLE))//标准库为小写下划线命名，我们使用大写开头
template<typename T>
concept PopFrontAble = requires(T x) { x.pop_front(); };

template<typename T>
concept IsUnsigned = std::is_unsigned<T>::value;

template<typename T>
concept IsSigned = std::is_signed<T>::value;

template<typename T>
concept IsInteger = std::is_integral<T>::value;

template<typename T>
concept IsReal = std::is_floating_point<T>::value;

//标准布局
template<typename T>
concept IsStandardLayout = std::is_standard_layout<T>::value;

//平凡类型，比is_standard_layout严格
template<typename T>
concept IsTrivial = std::is_trivial<T>::value;

//标准布局 与 平凡类型 的组合
template<typename T>
concept IsPod = std::is_pod<T>::value;

template<typename T>
concept IsNotPod = !std::is_pod<T>::value;

//! 平凡可复制 唯一可以使用std::memcpy和fstream::write/read的类型
template<typename T>
concept IsCopyable = std::is_trivially_copyable<T>::value;

//! 是内置数据类型
template<typename T>
concept IsBase = std::is_fundamental<T>::value;

//! 是指针类型
template<typename T>
concept IsPointer = std::is_pointer<T>::value;

//! 是枚举类型
template<typename T>
concept IsEnum = std::is_enum<T>::value;
#else
#define PopFrontAble typename
#define IsUnsigned typename
#define IsSigned typename
#define IsInteger typename
#define IsReal typename
#define IsStandardLayout typename
#define IsTrivial typename
#define IsPod typename
#define IsNotPod typename
#define IsCopyable typename
#define IsBase typename
#define IsPointer typename
#define IsEnum typename
#endif

}
