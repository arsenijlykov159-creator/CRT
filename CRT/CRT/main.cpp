#include <iostream>
#include "Support.h"
#include "OperationsWithArray.h"




int main() {

	int value_1{};
	int value_2{};

	std::cin >> value_1 >> value_2;

	//auto remains_1{ Remain::splitValueIntoRemains(value_1) };
	//auto remains_2{ Remain::splitValueIntoRemains(value_2) };

	//auto new_remains{ Operations::sumVector(remains_1, remains_2) };

	//auto new_sum{Remain::getValueByRemainder(Remain::getPrimeList())}

	auto remains_1{ Remain::splitValueIntoRemains(value_1) };
	auto remains_2{ Remain::splitValueIntoRemains(value_2) };

	std::cout << remains_1 << '\n';
	std::cout << remains_2 << '\n';

	auto primes{ remains_1.size() >= remains_2.size() ? Remain::getPrimeList(value_1) : Remain::getPrimeList(value_1) };
	std::size_t count{ primes.size() };

	auto new_remains{ Remain::sumRemains(remains_1, remains_2) };

	std::cout << new_remains << '\n';

	for (std::size_t i{ 0 }; i < count; ++i) {
		new_remains[i] %= primes[i];
	}

	std::cout << new_remains << '\n';

	std::cout << Remain::getValueByRemainder(primes, new_remains).value_or(-1) << '\n';
	

	return 0;
}