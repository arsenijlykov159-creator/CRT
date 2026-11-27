#include <iostream>
#include "Support.h"


template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}




int main() {

	while (true) {
		int a{};
		int b{};
		int c{};

		std::cin >> a >> b >> c;

		std::cout << Remain::first_degreeCon(a, b, c).value_or({ -1 }) << '\n';
	}



	return 0;
}