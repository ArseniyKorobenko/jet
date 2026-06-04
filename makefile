E = jet.exe
G = -g3 
G += -fsanitize=address,undefined
W = -Wall -Wextra
W += -Wno-pointer-sign -Wno-missing-field-initializers
W += -Wno-unused-variable -Wno-unused-parameter -Wno-macro-redefined -Wno-missing-braces
W += -Wno-deprecated-declarations -Wno-parentheses -Wno-unused-value
O = -O3 -ffast-math -march=skylake-avx512 -mavx512dq -mprefer-vector-width=512
run: $E; ./$<
$E: parse.c; clang $< -o $@ $W $G $O
# $E: main.c; clang $< -o $@ $W $G $O
build: $E
.PHONY: build run
