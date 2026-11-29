#if !defined(SUPPORT_H)
#define SUPPORT_H

#include <iostream>
#include <optional>
#include <cmath>
#include <vector>
#include <cassert>
#include <span>
#include "OperationsWithArray.h"
#include "Action.h"




namespace Remain {

	bool isPrime(long long value);

	std::vector<long long> getPrimeList(long long max);

	long long LCD(long long x, long y);

	std::optional<std::vector<long long>> first_degreeCon(long long coef, long long cterm, long long module);

	std::vector<long long> splitValueIntoRemains(long long value, const std::vector<long long>& modules);

	std::optional<long long> getValueByRemainder(std::vector<long long> modules, std::span<const long long> remains);

	std::vector<long long> doWithRemains(const std::vector<long long>& v1, const std::vector<long long>& v2, Operations::Action action);

}



#endif