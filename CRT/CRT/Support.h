#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <optional>
#include <cmath>
#include <vector>
#include <cassert>


namespace Remain {

	bool isPrime(std::size_t value);

	const std::vector<int>& getPrimeList(int max);

	int LCD(int x, int y);

	std::optional<std::vector<int>> first_degreeCon(int coef, int cterm, int module);

}



#endif