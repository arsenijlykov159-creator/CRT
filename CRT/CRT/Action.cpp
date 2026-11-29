#include "Action.h"



namespace Operations {

	Action convertToAction(char c) {
		using enum Action;

		switch (c) {
		case '+': return sum;
		case '-': return difference;
		case '*': return multiply;
		default: return unknown;
		}
	}


	void ignoreLine() {
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}


	Action getOperation() {

		while (true) {
			char c{};
			std::cin >> c;

			bool success{ std::cin };
			std::cin.clear();
			ignoreLine();

			Action result{ convertToAction(c) };
			if (success && result != Action::unknown) return result;
			else std::cerr << "Wrong Action\n";
		}
	}


	std::optional<long long> makeAction(long long x, long long y, Action action) {
		using enum Action;

		switch (action) {
		case sum: return x + y;
		case difference: return x - y;
		case multiply: return x * y;
		default: return {};
		}
	}
}