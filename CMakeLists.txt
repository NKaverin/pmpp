cmake_minimum_required(VERSION 3.24)
project(pmpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# The same warnings for every chapter
if (MSVC)
	set(warnings /W4)
else()
	set(warnings -Wall -Wextra)
endif()

add_subdirectory(ch01)