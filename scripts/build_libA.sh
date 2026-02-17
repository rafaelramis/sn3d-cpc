#!/bin/sh

# Exit immediately if a command fails
set -e

# Check number of arguments
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <module_name>"
    exit 1
fi

# this script 
# a) translates (./src/$1/*.r --> ./src/$1/*.c) assuming that *.r files contain
#    only C code delimited by /*C*/ comments
# b) compiles (./src/$1/*.c --> $./src/1/obj/*.o) using all includes in ($1/include)
# c) generates a library (./src/$1/obj/*.o --> ./lib/$1.a)

base=$(pwd)

dir=$base/src/$1
mkdir -p $dir/obj
cd $dir

for i in *.r
do 
   c=$(basename $i .r).c
   echo "/*PMQQG*/" >$c
   echo "#include \"D.h\"" >>$c
   cat $i >> $c
done

for i in *.c
do
   echo $i
   o=$(basename $i .c).o
   gcc -c -O -DLinux $i -I include -o obj/$o
done

cd $base/src/$1/obj

ar r lib.a *.o

mkdir -p $base/lib
mv lib.a $base/lib/$1.a
