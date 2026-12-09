cmake_minimum_required(VERSION 4.2)

project(Dynawall
	VERSION 0.0.1
	DESCRIPTION "Create dynamic wallpapers (background slide shows) for Gnome Shell."
	LANGUAGES C
)

add_executable(dynawall)

target_sources(dynawall
	PRIVATE
		src/main.c
)
