#!/bin/sh -x

B2D_INC="-I$(brew --prefix box2d)/include/"
B2D_LIB="-L$(brew --prefix box2d)/lib/"
B2D_OPT="${B2D_INC} ${B2D_LIB} -lbox2d"

RAYLIB_INC="-I$(brew --prefix raylib)/include"
RAYLIB_LIB="-L$(brew --prefix raylib)/lib"
RAYLIB_OPT="${RAYLIB_INC} ${RAYLIB_LIB} -lraylib"

c++ main.cpp -o b2d_raylib -std=c++2c ${B2D_OPT} ${RAYLIB_OPT}
