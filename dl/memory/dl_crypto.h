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
	void EncryptFast(unsigned char* p, size_t size);
	void DecryptFast(unsigned char* p, size_t size);


	std::wstring EncodeHan256(const Buffer& buf);
	Buffer DecodeHan256(const std::wstring& str);
}