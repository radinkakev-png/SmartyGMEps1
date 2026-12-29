cmake_minimum_required(VERSION 3.21)

project(
	smartygme
	LANGUAGES    C CXX ASM
	VERSION      1.0.0
	DESCRIPTION  "smartyGME"
)

psn00bsdk_add_executable(smartygme GPREL main.c)

psn00bsdk_add_cd_image(
	iso
	smartygme
	iso.xml
	DEPENDS smartygme system.cnf
)
