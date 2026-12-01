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
add_executable (Advent_Of_Code "Advent_Of_Code.cpp" "Advent_Of_Code.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
	set_property(TARGET Advent_Of_Code PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
