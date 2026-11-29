#include <iostream>
#include "Support.h"
#include "OperationsWithArray.h"




int main() {

	while (true) {
		int value_1{};
		int value_2{};

		std::cin >> value_1 >> value_2;

		auto modules{ Remain::getPrimeList(value_1 + value_2) };
		std::size_t count{ modules.size() };

		std::cout << "Break down the numbers into remainders (" << modules << "):\n";

		auto remains_1{ Remain::splitValueIntoRemains(value_1, modules) };
		auto remains_2{ Remain::splitValueIntoRemains(value_2, modules) };

		std::cout << value_1 << ": " << remains_1 << '\n' << value_2 << ": " << remains_2 << '\n';
		

		std::vector<long long> new_remains{ Remain::sumRemains(remains_1, remains_2) };

		for (std::size_t i{ 0 }; i < count; ++i) {
			new_remains[i] %= modules[i];
		}

		std::cout << "New sum remainders: " << new_remains << '\n';

		std::cout << "Result sum: " << Remain::getValueByRemainder(modules, new_remains).value_or(-1) << "\n\n";
	}

	
	

	return 0;
}