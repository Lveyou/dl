#include "dl_qr.h"

#include <qrcodegen.hpp>

#include <iostream>

namespace dl::QR
{
	using namespace qrcodegen;
	// Prints the given QrCode object to the console.
	void printQr(const QrCode& qr) {
		int border = 4;
		for (int y = -border; y < qr.getSize() + border; y++) {
			for (int x = -border; x < qr.getSize() + border; x++) {
				std::cout << (qr.getModule(x, y) ? "##" : "  ");
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
	}

	void Encode(std::string_view str)
	{
		const QrCode& qr = QrCode::encodeText("314159265358979323846264338327950288419716939937510",
			QrCode::Ecc::MEDIUM);

		printQr(qr);
	}
	
}

