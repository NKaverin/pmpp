#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "stream_kernels.hpp"
#include "timing.hpp"

using namespace std;

// median time across 7 runs, over reps for the first n elements
double median_seconds(Kernel kernel, vector<float>& a, vector<float>& b, vector<float>& c, size_t n, size_t reps) {
	vector<double> times;
	for (int run = 0; run < 7; ++run) {
		const auto start = Clock::now();
		for (size_t r = 0; r < reps; ++r) {
			kernel(a.data(), b.data(), c.data(), n);
		}
		times.push_back(seconds_since(start));
	}
	return median(times);
}

// report gb/s, counted - bytes per element, actual = bytes move every write first reads its cache line
void report(const char* name, Kernel kernel, vector<float>& a, vector<float>& b, vector<float>& c, size_t n, double counted, double actual) {
	// 2^26 / 2^ 24 = 4 reps for each
	const size_t reps = max<size_t>(1, (size_t{ 1 } << 26) / n);
	const double elements = static_cast<double>(n * reps);
	const double seconds = median_seconds(kernel, a, b, c, n, reps);
	cout << name << " counted " << counted * elements / seconds / 1e9 << " actual " << actual * elements / seconds / 1e9 << "\n";
}

int main() {
	constexpr size_t n = 1 << 24;
	vector<float> a(n, 1.0f);
	vector<float> b(n, 2.0f);
	vector<float> c(n, 0.0f);

	// each array is 64 mb
	// actual writes 4 x (reads + 2 x writes)
	report("copy (memcpy)", copy, a, b, c, n, 8, 8);
	report("scale", scale, a, b, c, n, 8, 12);
	report("add", add, a, b, c, n, 12, 16);
	report("triad", triad, a, b, c, n, 12, 16);
	report("fill (rep stos)", fill, a, b, c, n, 4, 4);
	report("fill_nt", fill_nt, a, b, c, n, 4, 4);
	report("copy_nt", copy_nt, a, b, c, n, 8, 8);
	// 2048 = 8kb per array (L1)
	report("fill 8 kb", fill, a, b, c, 2048, 4, 4);
	report("fill_nt 8 kb", fill_nt, a, b, c, 2048, 4, 4);
}