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

#include "render/dl_image.h"
//! 二维码生成
namespace dl::QR
{
	//! 纠错等级
	enum class Ecc
	{
		LOW = 0,  // The QR Code can tolerate about  7% erroneous codewords
		MEDIUM,  // The QR Code can tolerate about 15% erroneous codewords
		QUARTILE,  // The QR Code can tolerate about 25% erroneous codewords
		HIGH,  // The QR Code can tolerate about 30% erroneous codewords
	};
	Image* EncodeString(std::string_view str, Ecc ecc = Ecc::LOW);
}

