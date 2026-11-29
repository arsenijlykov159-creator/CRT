#include <iostream>
#include "Support.h"
#include "OperationsWithArray.h"
#include "Action.h"




int main() {

	while (true) {
		std::cout << "Enter a two non-negative values: ";

		long long value_1{};
		long long value_2{};

		std::cin >> value_1 >> value_2;

		if (value_1 < 0 || value_2 < 0) {
			std::cerr << "Can not work with negative values!\n";
			return 4;
		}

		std::cout << "Enter an operation: ";

		auto operation{ Operations::getOperation() };

		if (operation == Operations::Action::difference && (value_1 - value_2 < 0)) {
			std::cerr << "Can not work with negative values!\n";
			return 1;
		}
		if (operation == Operations::Action::multiply && (value_1 > std::numeric_limits<long long>::max() / value_2)) {
			std::cerr << "Long long size overflow!\n";
			return 2;
		}
		if (operation == Operations::Action::sum && (value_1 > std::numeric_limits<long long>::max() - value_2)) {
			std::cerr << "Long long size overflow!\n";
			return 3;
		}
		

		auto modules{ Remain::getPrimeList(Operations::makeAction(value_1, value_2, operation).value()) };
		std::size_t count{ modules.size() };

		std::cout << "Break down the numbers into remainders (" << modules << "):\n";

		auto remains_1{ Remain::splitValueIntoRemains(value_1, modules) };
		auto remains_2{ Remain::splitValueIntoRemains(value_2, modules) };

		std::cout << value_1 << ": " << remains_1 << '\n' << value_2 << ": " << remains_2 << '\n';
		

		std::vector<long long> new_remains{ Remain::doWithRemains(remains_1, remains_2, operation) };

		for (std::size_t i{ 0 }; i < count; ++i) {
			new_remains[i] %= modules[i];
		}

		std::cout << "New sum remainders: " << new_remains << '\n';

		std::cout << "Result sum: " << Remain::getValueByRemainder(modules, new_remains).value_or(-1) << "\n\n";
	}

	
	

	return 0;
}