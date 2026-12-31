#include <immintrin.h>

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

// 4 floats per store, to RAN without reading their chache
// it needs c + i on a 16byte boundary and n a multiple of 4
void fill_nt(float*, float*, float* c, size_t n) {
	const __m128 v = _mm_set1_ps(s);
	for (size_t i = 0; i < n; i += 4) {
		_mm_stream_ps(c + i, v);
	}
	// wait untill stored
	_mm_sfence();
}

void copy_nt(float* a, float*, float* c, size_t n) {
	for (size_t i = 0; i < n; i += 4) {
		_mm_stream_ps(c + i, _mm_load_ps(a + i));
	}
	_mm_sfence();
}
