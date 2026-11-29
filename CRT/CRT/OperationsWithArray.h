#if !defined(OPERATIONSWITHARRAY_H)
#define OPERATIONSWITHARRAY_H

#include <iostream>
#include <span>
#include <vector>
#include "Support.h"


template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}


template <typename T, std::size_t Size>
std::ostream& operator<<(std::ostream& out, std::span<T, Size> v) {
	for (const auto& element : v) out << element << ' ';
	return out;
}


namespace Operations {

	template <typename T, std::size_t Size>
	std::size_t multOArray(std::span<T, Size> s) {
		std::size_t result{ 1 };

		for (const auto& element : s) result *= static_cast<std::size_t>(element);

		return result;
	}


	

}






#endif