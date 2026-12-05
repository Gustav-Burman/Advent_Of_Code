# CMakeList.txt : CMake project for Advent_Of_Code, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
	cmake_policy(SET CMP0141 NEW)
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Advent_Of_Code")

# Add source to this project's executable.
add_executable (Day1 "2026/Day1/day1.cpp" "2026/utils/utils.h" "2026/Day2/day2.cpp")
add_executable (Day2 "2026/Day2/day2.cpp" "2026/utils/utils.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
	set_property(TARGET Day1 PROPERTY CXX_STANDARD 20)
endif()
target_compile_definitions(Day1 PRIVATE INPUT_DIR="${CMAKE_SOURCE_DIR}/2026/Day1")
target_compile_definitions(Day2 PRIVATE INPUT_DIR="${CMAKE_SOURCE_DIR}/2026/Day2")

# TODO: Add tests and install targets if needed.
