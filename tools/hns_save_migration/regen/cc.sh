#!/bin/bash
# usage: cc.sh v1|v2 file.c -> prints .word values of array "probe"
v=$1; f=$2
/opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc -mthumb -mthumb-interwork -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -std=gnu17 -DMODERN=1 -DPOKEMON_HNS=1 $EXTRA -S -o $v.s -iquote $v/include -iquote $v/gflib -iquote $v "$f" 2>&1 | grep -m8 -E "error|fatal"
awk '/^probe:/{p=1;next} p&&/\.word/{printf "%s ",$2} p&&/^[a-zA-Z_]+:/{p=0}' $v.s; echo
