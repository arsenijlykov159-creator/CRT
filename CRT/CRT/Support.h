#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <optional>
#include <cmath>
#include <vector>
#include <cassert>
#include <span>
#include <algorithm>


template <typename T, std::size_t Size>
std::ostream& operator<<(std::ostream& out, std::span<T, Size> v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}



template <typename T, std::size_t Size>
std::size_t multOArray(std::span<T, Size> s) {
	std::size_t result{ 1 };

	for (const auto& element : s) result *= static_cast<std::size_t>(element);

	return result;
}

namespace Remain {

	bool isPrime(std::size_t value);

	std::span<const int> getPrimeList(int max);

	int LCD(int x, int y);

	std::optional<std::vector<int>> first_degreeCon(int coef, int cterm, int module);

	std::optional<int> getValueByRemainder(std::span<const int> modules, std::span<const int> remains);

}



#endif