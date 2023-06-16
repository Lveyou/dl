#include "dl_type.h"

using namespace dl;

int main()
{
	Point a{100, 100};
	Point b{200, 200};

	Point c = a + b;

	return 0;
}