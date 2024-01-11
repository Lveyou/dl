/**
* @file		dl_qr.h
* @brief	二维码相关
*
*
* @version	1.0
* @author	lveyou
* @date		24-01-11
*
* @note		只支持生成
*/
#pragma once

#include <string_view>

namespace dl::QR
{
	void Encode(std::string_view str);
}

