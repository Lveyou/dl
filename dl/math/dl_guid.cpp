#include "dl_guid.h"

namespace dl
{

	time_t UidGenerator::_tStart = 1768903690000u;
	time_t UidGenerator::_tCur = 0;
	uint32_t UidGenerator::_i = 0;
	uint64_t UidGenerator::_user = 0;

}

