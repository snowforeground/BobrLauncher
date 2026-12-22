#!/bin/bash
cmake -S ./ -B ./launcher/build/
make -C ./launcher/build/
cp ./launcher/build/compile_commands.json ./
