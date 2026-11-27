#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <optional>
#include <cmath>
#include <vector>


namespace Remain {


	int LCD(int x, int y);

	std::optional<std::vector<int>> first_degreeCon(int coef, int cterm, int module);

}



#endif