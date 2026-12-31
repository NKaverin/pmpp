add_executable(bandwidth bandwidth.cpp timing.hpp)
target_compile_options(bandwidth PRIVATE ${warnings})
add_executable(stream stream.cpp stream_kernels.cpp stream_kernels.hpp timing.hpp)
target_compile_options(stream PRIVATE ${warnings})