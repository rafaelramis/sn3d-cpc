#!/bin/sh

# Exit immediately if a command fails
set -e

# Check number of arguments
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <module_name>"
    exit 1
fi

# this script 
# a) translates (./src/$1/*.r --> ./src/$1/*.c) by executing bin/r94
# b) compiles (./src/$1/*.c --> $./src/1/obj/*.o) using all includes in ($1/include)
# c) generates a library (./src/$1/obj/*.o --> ./lib/$1.a)

base=$(pwd)
dir=$base/src/$1
mkdir -p $dir/obj
cd $dir

for r in *.r
do 
   name=$(basename $r .r)
   c=$name.c
   o=obj/$name.o
   t=$name.t
   if [ ! -f "$o" ] || [ "$r" -nt "$o" ]; then
       echo compile $r to $o
       $base/bin/r94 "$r" 
       rm "$t"
       gcc -c -O -DLinux "$c" -I include -o "$o"
   fi
done

mkdir -p $base/lib
A=$base/src/$1/obj
B=$base/lib/$1.a

if [ ! -f "$B" ] || find "$A" -type f -name '*.o' -newer "$B" | grep -q .; then
    echo "Regenerando librería "lib/$1.a
    ar rcs "$B" "$A"/*.o
fi
