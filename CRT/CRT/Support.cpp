#include "Support.h"



namespace Remain{


	bool isPrime(long long value) {
		if (value <= 1) return false;

		for (long long i{ 2 }; i * i <= value; ++i) {
			if (value % i == 0) return false;
		}

		return true;
	}


	std::vector<long long> getPrimeList(long long max) {
		assert(max >= 0 && "Remain::getPrimeList(): max must be >= 0");

		std::vector<long long> prime_list{ 2 };
		long long mult{ 2 };

		for (long long i{ 3 }; mult <= max; ++i) {
			if (isPrime(i)) {
				mult *= i;
				prime_list.push_back(i);
			}
		}

		return prime_list;
	}


	long long LCD(long long x, long long y) {
		if (!x) return std::abs(y);
		if (!y) return std::abs(x);

		long long abs_x{ std::abs(x) };
		long long abs_y{ std::abs(y) };

		auto max{ abs_x >= abs_y ? abs_x : abs_y };
		auto min{ max == abs_x ? abs_y : abs_x };

		if (max % min == 0) return min;
		return LCD(min, max % min);
	}


	std::optional<std::vector<long long>> first_degreeCon(long long coef, long long cterm, long long module) {
		coef = ((coef % module) + module) % module;

		while (cterm >= module) cterm -= module;
		while (cterm < 0) cterm += module;

		long long lcd{ LCD(coef, module) };
		long long test{ cterm % lcd };

		if (test != 0) return {};

		long long size{ lcd };
		std::vector<long long> result(size);

		for (long long i{ 0 }; i < module && lcd > 0; ++i) {
			if ((coef * i) % module == cterm) {
				result[size - lcd] = i;
				--lcd;
			}
		}

		return result;
	}


	std::vector<long long> splitValueIntoRemains(long long value, const std::vector<long long>& modules) {
		std::size_t count{ modules.size() };
		if (count == 0) return {};

		std::vector<long long> remains(count);

		for (std::size_t i{ 0 }; i < count; ++i) {
			remains[i] = value % modules[i];
		}

		return remains;
	}


	std::optional<long long> getValueByRemainder(std::vector<long long> modules, std::span<const long long> remains) {
		std::size_t size{ modules.size() };

		for (std::size_t i{ 0 }; i < size; ++i) {
			for (std::size_t j{ i + 1 }; j < size; ++j) {
				if (LCD(modules[i], modules[j]) != 1) return {};
			}
		}

		std::size_t max_module{ Arr::multOArray(std::span{ modules }) };

		std::vector<long long> support_remains(size);

		for (std::size_t i{ 0 }; i < size; ++i) {
			auto result{ first_degreeCon(static_cast<long long>(max_module) / modules[i], 1, modules[i]) };

			if (!result || result.value().size() > 1) return {};
			support_remains[i] = result.value()[0];
		}

		long long result_value{};
		for (std::size_t i{ 0 }; i < size; ++i) result_value += remains[i] * static_cast<long long>(max_module) / modules[i] * support_remains[i];

		auto itog{ first_degreeCon(1, result_value, static_cast<long long>(max_module)) };
		if (!itog || itog.value().size() > 1) return {};
		return itog.value()[0];
	}


	std::vector<long long> doWithRemains(const std::vector<long long>& v1, const std::vector<long long>& v2, Operations::Action action) {
		if (action == Operations::Action::unknown) return {};

		std::size_t size_1{ v1.size() };
		std::size_t size_2{ v2.size() };

		std::size_t min_size{ size_1 <= size_2 ? size_1 : size_2 };
		std::size_t max_size{ min_size == size_1 ? size_2 : size_1 };
		const long long* num{ max_size == size_1 ? v1.data() : v2.data() };

		std::vector<long long> result(max_size);
		std::size_t i{ 0 };

		for (; i < min_size; ++i) {
			result[i] = Operations::makeAction(v1[i], v2[i], action).value();
		}

		for (; i < max_size; ++i) {
			result[i] = num[i];
		}

		return result;
	}

}