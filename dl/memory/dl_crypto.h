/**
* @file		dl_crypto.h
* @brief	密码算法
*
* @version	1.0
* @author	lveyou
* @date		24-02-01
*
* @note		
*/
#pragma once

#include "dl_buffer.h"
//! 加解密算法
namespace dl::Crypto
{
/**
* @brief 快速异或加密
* @param buf 缓冲区
* @note 不会失败
*/
void EncryptXor(BufferView buf);
void DecryptXor(BufferView buf);

/**
* @brief 中文映射编码
* @param buf 缓冲区
* @retval 编码后的字符串
* @note 不会失败
*/
std::wstring EncodeHan256(BufferView buf);
/**
* @brief 中文映射编码
* @param str 字符串
* @retval 解码后的内存
* @note 失败后将buf置空
*/
bool DecodeHan256(const std::wstring& str, Buffer& buf);

/**
* @brief crc32哈希
* @param[in] buf 缓冲区
* @param[in] crc 初值
* @note 不会失败
*/
uint32_t HashCrc32(BufferView buf, uint32_t crc = 0);

#ifndef DL_DISABLE_OPENSSL

/**
* @brief base64编码
* @param buf 缓冲区
* @retval 编码后字符串
* @note 不会失败
*/
std::string EncodeBase64(BufferView buf);
/**
* @brief base64解码
* @param buf 缓冲区
* @retval 编码后字符串
* @note 失败后将buf置空
*/
bool DecodeBase64(std::string_view str, Buffer& buf);

/**
* @brief md5哈希
* @param buf 缓冲区
* @note 不会失败
*/
std::array<std::byte, 16> HashMd5(BufferView buf);

#endif

}