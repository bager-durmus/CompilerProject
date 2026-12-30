cmake_minimum_required(VERSION 3.20)

project(CompilerProject
	VERSION 1.0
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(compiler
	main.cpp
	src/Lexer.cpp
	src/Parser.cpp
	src/CodeGenerator.cpp
	src/Vm.cpp
	src/SemanticAnalyzer.cpp
)

target_include_directories(compiler PRIVATE include)

if(MSVC)
	target_compile_options(compiler PRIVATE /W4)
else()
	target_compile_options(compiler PRIVATE -Wall -Wextra )
endif()

target_compile_options(compiler PRIVATE -fsanitize=address -g)
target_link_options(compiler PRIVATE -fsanitize=address)



