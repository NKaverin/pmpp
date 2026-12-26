#include <chrono>
#include <cstddef>
#include <iostream>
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
	cout << "last " << c[n - 1] << "\n";

}