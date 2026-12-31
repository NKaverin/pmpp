#pragma once

#include <cstddef>

// same arrays for all kernels
using Kernel = void(*)(float* a, float* b, float* c, std::size_t n);

void copy(float* a, float* b, float* c, std::size_t n);
void scale(float* a, float* b, float* c, std::size_t n);
void add(float* a, float* b, float* c, std::size_t n);
void triad(float* a, float* b, float* c, std::size_t n);
void fill(float* a, float* b, float* c, std::size_t n);
void fill_nt(float* a, float* b, float* c, std::size_t n);
void copy_nt(float* a, float* b, float* c, std::size_t n);

