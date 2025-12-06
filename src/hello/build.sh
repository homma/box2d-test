#!/bin/sh -x

B2D_INC="-I$(brew --prefix box2d)/include/"
B2D_LIB="-L$(brew --prefix box2d)/lib/"
B2D_OPT="${B2D_INC} ${B2D_LIB} -lbox2d"

c++ main.cpp -o b2d_hello -std=c++2c ${B2D_OPT}
