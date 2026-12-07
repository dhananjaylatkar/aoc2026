#!/usr/bin/env bash

DAY=$1
SRC_DIR=src
BUILD_DIR=build
INPUT_DIR=input

printf -v DAY '%02d' "${DAY}"

SRC=${SRC_DIR}/day_${DAY}.cpp
OUT=${BUILD_DIR}/day_${DAY}
INPUT=${INPUT_DIR}/day_${DAY}.input

mkdir -p ${BUILD_DIR}

echo "Build: (clang++ -o ${OUT} ${SRC})"
clang++ -o ${OUT} ${SRC}

if [ -f ${OUT} ]; then
    echo "Run: (${OUT} < ${INPUT})"
    ${OUT} < ${INPUT}
fi
