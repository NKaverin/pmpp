#include "stream_kernels.hpp"

using namespace std;

// scalar
constexpr float s = 3.0f;

void copy(float* a, float*, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		c[i] = a[i];
	}
}

void scale(float*, float* b, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		b[i] = s * c[i];
	}
}

void add(float* a, float* b, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		c[i] = a[i] + b[i];
	}
}

void triad(float* a, float* b, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		a[i] = b[i] + s * c[i];
	}
}

void fill(float*, float*, float* c, size_t n) {
	for (size_t i = 0; i < n; ++i) {
		c[i] = s;
	}
}
