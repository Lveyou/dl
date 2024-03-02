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
void EncryptFast(BufferView buf);
void DecryptFast(BufferView buf);

//! 中文映射编码
[[nodiscard]]
std::wstring EncodeHan256(BufferView buf);
Buffer DecodeHan256(const std::wstring& str);

#ifndef DL_DISABLE_OPENSSL

//! base64编码
std::string EncodeBase64(BufferView buf);
#endif

}