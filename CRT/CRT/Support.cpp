#include "Support.h"



namespace Remain{


	bool isPrime(std::size_t value) {
		if (value <= 0) return false;

		for (std::size_t i{ 2 }; i * i <= value; ++i) {
			if (value % i == 0) return false;
		}

		return true;
	}


	const std::vector<int>& getPrimeList(int max) {
		assert(max > 0);

		static std::vector<int> prime_list{ 2 };
		static std::size_t mult{ 2 };

		for (int i{ prime_list.back() + 1 }; ; ++i) {
			if (isPrime(static_cast<std::size_t>(i))) {
				prime_list.push_back(i);
				mult *= static_cast<std::size_t>(i);
			}

			if (mult >= max) break;
		}

		return prime_list;
	}


	int LCD(int x, int y) {
		if (!x) return y;
		if (!y) return x;

		int abs_x{ std::abs(x) };
		int abs_y{ std::abs(y) };

		int max{ abs_x >= abs_y ? abs_x : abs_y };
		int min{ max == abs_x ? abs_y : abs_x };

		if (max % min == 0) return min;
		return LCD(min, max % min);
	}


	std::optional<std::vector<int>> first_degreeCon(int coef, int cterm, int module) {
		while (coef >= module) coef -= module;
		while (coef < 0) coef += module;

		while (cterm >= module) cterm -= module;
		while (cterm < 0) cterm += module;

		int lcd{ LCD(coef, module) };
		int test{ cterm % lcd };

		if (test != 0) return {};

		int size{ lcd };
		std::vector<int> result(size);

		for (int i{ 0 }; i < module && lcd > 0; ++i) {
			if ((coef * i) % module == cterm) {
				result[size - lcd] = i;
				--lcd;
			}
		}

		return result;
	}

}