E = jet.exe
G = -g3 -fsanitize=address,undefined
W = -Wall -Wextra
W += -Wno-pointer-sign -Wno-missing-field-initializers
W += -Wno-unused-variable -Wno-unused-parameter -Wno-macro-redefined -Wno-missing-braces
W += -Wno-deprecated-declarations -Wno-parentheses -Wno-unused-value
O = -O3 -ffast-math -march=skylake-avx512 -mavx512dq -mprefer-vector-width=512
$E: main.c; clang main.c -o $E $W $G $O -DUSE_AVX2
run: $E; ./$E
build: $E
.PHONY: build run
