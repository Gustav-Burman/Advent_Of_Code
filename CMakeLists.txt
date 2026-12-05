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

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

function(add_day YEAR DAY)
	set(TARGET_NAME Day${DAY})
	set(DAY_DIR "${CMAKE_SOURCE_DIR}/${YEAR}/Day${DAY}")

	add_executable (${TARGET_NAME} "${DAY_DIR}/day${DAY}.cpp" "${CMAKE_SOURCE_DIR}/${YEAR}/utils/utils.h")
	target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/${YEAR}/utils")
	target_compile_definitions(${TARGET_NAME} PRIVATE INPUT_DIR="${DAY_DIR}")
endfunction()

add_day(2026 1)
add_day(2026 2)
add_day(2026 3)

# TODO: Add tests and install targets if needed.
