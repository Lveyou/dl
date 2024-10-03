#include "dl_qr.h"

#include <qrcodegen.hpp>

#include <iostream>
#include "base/dl_color.h"
#include "dl_range.h"

namespace dl::QR
{
	using namespace qrcodegen;

	Image* EncodeString(std::string_view str, dl::QR::Ecc ecc)
	{
		const QrCode& qr = QrCode::encodeText(str.data(), (QrCode::Ecc)ecc);

		Image* ret = createImage(Fill::Size<2>(qr.getSize()), ColorDef::WHITE);
		
		for (unsigned y = 0; y < (unsigned)qr.getSize(); ++y)
		{
			for (unsigned x = 0; x < (unsigned)qr.getSize(); ++x)
			{
				if (qr.getModule((int)x, (int)y))
					ret->Set(y, x, 0xff000000);
				else
					ret->Set(y, x, 0xffffffff);
			}
		}
		return ret;
	}
	
}

