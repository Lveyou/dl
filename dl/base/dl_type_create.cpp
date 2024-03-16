#include "dl_type_create.h"

#include "dl_range.h"
#include "io/dl_log.h"
#include "math/dl_align.h"

namespace dl
{

Quad createQuad(const QuadParam& param)
{
	if(Every::Zero(param._size))
	{
		log_warn("size为0！");
		return {};
	}
	
	Quad ret = createQuad(param._size, false);
	if(!param._exAnchor.empty())
	{
		ret -= toPosition(Align::Anchor2Point(param._size, param._exAnchor));
	}
	else
	{
		ret -= param._anchor;
	}
	if(param._exScale.has_value())
		ret *= toLonger(param._exScale.value());
	else
	{
		for(auto& iter : ret)
		{
			iter[0] *= param._scaleX;
			iter[1] *= param._scaleY;
		}
	}

	if(param._filpX)
	{
		std::swap(ret[0][0], ret[1][0]);
		std::swap(ret[2][0], ret[3][0]);
	}
	if(param._filpY)
	{
		std::swap(ret[0][1], ret[3][1]);
		std::swap(ret[1][1], ret[2][1]);
	}
	return ret;
}

}
