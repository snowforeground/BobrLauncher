#!/bin/bash

cmake -S ./ -B ./build/ -j$(nproc)
make -C ./build/
