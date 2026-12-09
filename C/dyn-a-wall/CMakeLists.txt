cmake_minimum_required(VERSION 4.2)

project(Dynawall
	VERSION 0.0.1
	DESCRIPTION "Create dynamic wallpapers (background slide shows) for Gnome Shell."
	LANGUAGES C
)

add_library(answer src/answer.c)

add_executable(dynawall)

target_sources(dynawall
	PRIVATE
		src/main.c
)

add_executable(test_answer tests/test_answer.c)

target_link_libraries(test_answer PRIVATE answer)

enable_testing()

add_test(
	NAME a_test
	COMMAND $<TARGET_FILE:test_answer>
)
