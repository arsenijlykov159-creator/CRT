#include <iostream>
#include "Support.h"


template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}




int main() {

	for (int i{ 1 }; i < 1000; ++i) {

		auto primes{ Remain::getPrimeList(i) };
		std::size_t count{ primes.size() };

		std::vector<int> decompose(count);

		for (std::size_t j{ 0 }; j < count; ++j) {
			decompose[j] = i % primes[j];
		}

		//std::cout << decompose << '\n';

		auto initial_value{ Remain::getValueByRemainder(primes, decompose) };

		assert(initial_value.value() == i);
	}

	

	return 0;
}