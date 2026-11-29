#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <optional>
#include <cmath>
#include <vector>
#include <cassert>
#include <span>
#include "OperationsWithArray.h"




namespace Remain {

	bool isPrime(long long value);

	std::vector<long long> getPrimeList(long long max);

	long long LCD(long long x, long y);

	std::optional<std::vector<long long>> first_degreeCon(long long coef, long long cterm, long long module);

	std::vector<long long> splitValueIntoRemains(long long value);

	std::optional<long long> getValueByRemainder(std::vector<long long> modules, std::span<const long long> remains);

	template <typename T>
	std::vector<T> sumRemains(const std::vector<T>& v1, const std::vector<T>& v2) {
		std::size_t size_1{ v1.size() };
		std::size_t size_2{ v2.size() };

		std::size_t min_size{ size_1 <= size_2 ? size_1 : size_2 };
		std::size_t max_size{ min_size == size_1 ? size_2 : size_1 };
		const T* num{ max_size == size_1 ? v1.data() : v2.data()};

		std::vector<T> result(max_size);
		std::size_t i{ 0 };

		for (; i < min_size; ++i) {
			result[i] = v1[i] + v2[i];
		}

		for (; i < max_size; ++i) {
			result[i] = num[i];
		}

		return result;
	}

}



#endif