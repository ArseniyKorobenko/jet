E = jet.exe
G = -g3 
G += -fsanitize=address,undefined,array-bounds
W = -Wall -Wextra
W += -Wno-pointer-sign -Wno-missing-field-initializers
W += -Wno-unused-variable -Wno-unused-parameter -Wno-macro-redefined -Wno-missing-braces
W += -Wno-deprecated-declarations -Wno-parentheses -Wno-unused-value
O = -O2 -ffast-math -march=skylake-avx512 -mavx512dq -mprefer-vector-width=512
# O = -O0 -ffast-math -march=native -mavx512dq -mavx512bw -mmacosx-version-min=13.7.8
run: $E; ./$<
$E: parse.c; clang $< -o $@ $W $G $O
$E: makefile
# $E: main.c; clang $< -o $@ $W $G $O
build: $E
.PHONY: build run
