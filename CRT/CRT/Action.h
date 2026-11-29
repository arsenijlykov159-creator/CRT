#if !defined(ACTION_H)
#define ACTION_H

#include <iostream>
#include <numeric>
#include <optional>
#include <utility>


namespace Operations {

	enum class Action {
		unknown,
		sum,
		difference,
		multiply,
		maxAction,
	};

	
	Action convertToAction(char c);


	void ignoreLine();


	std::pair<long long, long long> getValues();


	Action getOperation();


	std::optional<long long> makeAction(long long x, long long y, Action action);

}











#endif