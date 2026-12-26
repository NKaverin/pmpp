#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

double seconds_since(Clock::time_point start) {
	const chrono::duration<double> elapsed = Clock::now() - start;
	return elapsed.count();
}

void add(const float* a, const float* b, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		c[i] = a[i] + b[i];
	}
}

double median(vector<double> values) {
	sort(values.begin(), values.end());
	return values[values.size() / 2];
}

double add_gbps(const float* a, const float* b, float* c, size_t n, size_t reps) {
	vector<double> times;
	for (int run = 0; run < 7; ++run) {
		const auto start = Clock::now();
		for (size_t r = 0; r < reps; ++r) {
			add(a, b, c, n);
		}
		times.push_back(seconds_since(start));
	}
	const size_t bytes = 3 * sizeof(float) * n * reps;
	return static_cast<double>(bytes) / median(times) / 1e9;
}

int main() {
	cout << "bytes per float " << sizeof(float) << "\n";
	constexpr size_t n = 1 << 24;
	const auto start = Clock::now();
	vector<float> a(n, 1.0f);
	vector<float> b(n, 2.0f);
	vector<float> c(n);
	cout << "fill seconds " << seconds_since(start) << "\n";
	
	const size_t bytes = 3 * sizeof(float) * n;
	for (int run = 0; run < 10; ++run) {
		const auto add_start = Clock::now();
		add(a.data(), b.data(), c.data(), n);
		const double seconds = seconds_since(add_start);
		cout << "run  " << run << " " << static_cast<double>(bytes) / seconds / 1e9 << "\n";
	}
	cout << "median " << add_gbps(a.data(), b.data(), c.data(), n, 1) << "\n";
	cout << "last " << c[n - 1] << "\n";
	ofstream csv("bandwidth.csv");
	csv << "elements, working_set_bytes, gbps\n";
	for (size_t size = 256; size <= n; size += size / 2) {
		const size_t reps = max<size_t>(1, (size_t{ 1 } << 26) / size);
		const double gbps = add_gbps(a.data(), b.data(), c.data(), size, reps);
		const size_t working_set = 3 * sizeof(float) * size;
	    cout << "kb " << working_set / 1024 << " gbs " << gbps << "\n";
		csv << size << "," << working_set << "," << gbps << "\n";
	}
}