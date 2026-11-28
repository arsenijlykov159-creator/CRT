#include "Support.h"



namespace Remain{


	bool isPrime(std::size_t value) {
		if (value <= 0) return false;

		for (std::size_t i{ 2 }; i * i <= value; ++i) {
			if (value % i == 0) return false;
		}

		return true;
	}


	std::span<const int> getPrimeList(int max) {
		assert(max > 0);

		static std::vector<int> prime_list{ 2 };
		static int mult{ 2 };

		if (mult == max) return std::span<int>(prime_list);
		if (mult < max) {
			for (int i{ prime_list.back() + 1 }; mult < max; ++i) {
				if (isPrime(static_cast<std::size_t>(i))) {
					mult *= i;
					prime_list.push_back(i);
				}
			}

			return std::span<int>{prime_list};
		}

		if (max == 1) return std::span<int>{prime_list.begin(), 1};

		int new_mult{ 1 };
		std::size_t i{ 0 };

		for (; new_mult < max; ++i) {
			new_mult *= prime_list[i];
		}

		return std::span<int>{prime_list.begin(), i};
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





	std::optional<int> getValueByRemainder(std::span<const int> modules, std::span<const int> remains) {
		if (std::all_of(remains.begin(), remains.end(), [](int x) {
			return (x == 0);
			})) return multOArray(modules);

		std::size_t size{ modules.size() };

		for (std::size_t i{ 0 }; i < size; ++i) {
			for (std::size_t j{ i + 1 }; j < size; ++j) {
				if (LCD(modules[i], modules[j]) != 1) return {};
			}
		}

		std::size_t max_module{ multOArray(modules)};
		//for (auto mod : modules) max_module *= static_cast<std::size_t>(mod);

		std::vector<int> support_remains(size);

		for (std::size_t i{ 0 }; i < size; ++i) {
			auto result{ first_degreeCon(static_cast<int>(max_module) / modules[i], 1, modules[i]) };

			if (!result || result.value().size() > 1) return {};
			support_remains[i] = result.value()[0];
		}

		int result_value{};
		for (std::size_t i{ 0 }; i < size; ++i) result_value += remains[i] * static_cast<int>(max_module) * support_remains[i] / modules[i];

		auto itog{ first_degreeCon(1, result_value, static_cast<int>(max_module)) };
		if (!itog || itog.value().size() > 1) return {};
		else return itog.value()[0];
	}

}