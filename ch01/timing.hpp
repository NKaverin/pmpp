#pragma once

#include <algorithm>
#include <chrono>
#include <vector>

using Clock = std::chrono::steady_clock;

// seconds from start to now
inline double seconds_since(Clock::time_point start) {
	const std::chrono::duration<double> elapsed = Clock::now() - start;
	return elapsed.count();
}

// median value: sort + return middle
inline double median(std::vector<double> values) {
	std::sort(values.begin(), values.end());
	return values[values.size() / 2];
}