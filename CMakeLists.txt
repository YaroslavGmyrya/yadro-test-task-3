cmake_minimum_required(VERSION 4.2.3)

project(main LANGUAGES CXX)
set(CMAKE_BUILD_TYPE Debug)

find_package(spdlog REQUIRED)
find_package(Python3 REQUIRED COMPONENTS Development NumPy)

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFTW3 REQUIRED fftw3)

set(SRC
    src/main.cpp
    src/dsp_module.cpp
    src/simulation.cpp
)

add_executable(main ${SRC})

target_include_directories(main PRIVATE ${Python3_INCLUDE_DIRS} ${Python3_NumPy_INCLUDE_DIRS} ${FFTW3_INCLUDE_DIRS})

target_link_libraries(main PRIVATE spdlog::spdlog Python3::Python Python3::NumPy ${FFTW3_LIBRARIES})

