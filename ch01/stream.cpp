#include <cstddef>
#include <iostream>
#include <vector>

#include "stream_kernels.hpp"

using namespace std;

int main() {
	constexpr size_t n = 1 << 24;
	vector<float> a(n, 1.0f);
	vector<float> b(n, 2.0f);
	vector<float> c(n, 0.0f);

	// each array is 64 mb
	copy(a.data(), b.data(), c.data(), n);
	scale(a.data(), b.data(), c.data(), n);
	add(a.data(), b.data(), c.data(), n);
	triad(a.data(), b.data(), c.data(), n);
	cout << a[0] << b[0] << c[0];
}