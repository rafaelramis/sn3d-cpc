#!/bin/sh

# Exit immediately if a command fails
set -e

# Check number of arguments
if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <program_name> <lib1> <lib2> ..."
    exit 1
fi

#define variables and create temporal directory
base=$(pwd)
name=$1
code="_"$name"0"
tempo=$base/tempo.$$
mkdir -p $tempo
cd $tempo

# create source code: main() calling the named subroutine
cat >main.c <<EOF
void DStart();
void DLibera();
void DStop();
int *$code();
void main(argc,argv)int argc;char ** argv;
{
   DStart(argc,argv);
   DLibera($code());
   DStop();
}
EOF

# get list of libraries
shift
libs=""
for i in "$@"; do
    libs="$libs $base/lib/$i.a"
done

# build executable
gcc -o $name main.c $libs -lm

#move executable
mkdir -p $base/bin
mv $name $base/bin

#delete temporal directory
rm -rf $tempo
