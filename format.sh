#! /bin/env bash
shopt -s globstar
for f in **/*.cpp; do
    clang-format -i $f
done

for f in **/*.hpp; do
    clang-format -i $f
done