#include <iostream>
#include "Support.h"


template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}




int main() {

	while (true) {
		int value{};

		std::cin >> value;

		auto primes{ Remain::getPrimeList(value) };
		std::size_t count{ primes.size() };

		std::vector<int> decompose(count);

		for (std::size_t i{ 0 }; i < count; ++i) {
			decompose[i] = value % primes[i];
		}

		std::cout << decompose << '\n';
	}

	

	return 0;
}