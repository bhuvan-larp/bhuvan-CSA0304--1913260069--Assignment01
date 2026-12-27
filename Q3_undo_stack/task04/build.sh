#!/bin/sh
# Run from the question folder:  sh task04/build.sh
set -e
mkdir -p build
gcc -std=c99 -Wall -Wextra -O2 -Icommon -c common/stack.c -o build/stack.o
gcc -std=c99 -Wall -Wextra -O2 -Icommon -c task03/main.c -o build/main.o
gcc build/stack.o build/main.o -o build/editor
echo "built build/editor"
