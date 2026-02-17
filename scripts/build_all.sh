#!/bin/sh

# Exit immediately if a command fails
set -e

scripts/build_r94.sh
scripts/build_libB.sh 26_Radia_CPC
scripts/build_libB.sh examples-1.1
scripts/build_libB.sh libA-1.2
scripts/build_libB.sh lib-4.3
scripts/build_libB.sh kernel-4.4
scripts/build_code.sh R26_example 26_Radia_CPC libA-1.2 lib-4.3 kernel-4.4
