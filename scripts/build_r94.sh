#!/bin/sh

if [ ! -f bin/r94 ]; then
   scripts/build_libA.sh kernel-4.4
   scripts/build_libA.sh transl-4.3
   scripts/build_code.sh r94 transl-4.3 kernel-4.4 
fi
