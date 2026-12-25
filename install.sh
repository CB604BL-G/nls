#!/bin/bash
./build.sh
cmake --install ./.build/ --prefix "${PREFIX:-/usr/local}"
