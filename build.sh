#!/bin/sh
set -eu
cd "$(dirname "$0")"
clang --target=arm-linux-gnueabi -march=armv5te -c game_music.S -o game_music.o
clang --target=arm-linux-gnueabi -march=armv5te -marm -O2 -ffreestanding -fno-builtin -fno-stack-protector -nostdlib -static -fuse-ld=lld -Wl,-e,_start prototype.c game_music.o -o 99things.gpe
rm game_music.o
