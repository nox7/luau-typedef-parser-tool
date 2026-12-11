cmake_minimum_required(VERSION 3.20)
project(LuauTypeDefParser LANGUAGES C CXX)

include(FetchContent)

set(LUAU_BUILD_CI OFF)
set(LUAU_BUILD_TESTS OFF)

FetchContent_Declare(
	luau
	GIT_REPOSITORY https://github.com/luau-lang/luau.git
	GIT_TAG 0.749
)
FetchContent_MakeAvailable(luau)

add_executable(luau-type-def-parser main.cpp)
target_link_libraries(luau-type-def-parser PRIVATE Luau.Ast Luau.Analysis)