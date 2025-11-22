cmake_minimum_required(VERSION 3.16)
project(newyear_server)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_POSITION_INDEPENDENT_CODE OFF)

# pthread may be required
find_package(Threads REQUIRED)

find_package(nlohmann_json REQUIRED)

# Third-party library
add_subdirectory(src)
add_subdirectory(test)
add_subdirectory(third_party)