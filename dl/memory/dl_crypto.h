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

namespace dl::Crypto
{
//! 快速异或加密
void EncryptXor(BufferView buf);
void DecryptXor(BufferView buf);

//! 中文映射编码
[[nodiscard]]
std::wstring EncodeHan256(BufferView buf);
Buffer DecodeHan256(const std::wstring& str);


//! crc32哈希
uint32_t HashCrc32(BufferView buf);

#ifndef DL_DISABLE_OPENSSL

//! base64编码
std::string EncodeBase64(BufferView buf);
Buffer DecodeBase64(std::string_view str);

//! md5哈希
std::array<std::byte, 16> HashMd5(BufferView buf);

#endif

}