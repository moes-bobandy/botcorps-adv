#!/bin/bash
# usage: build7.sh SPREAD out
cd /tmp/r67/tree76 && g++ -O1 -std=c++17 $(cat /tmp/mock/mock/tour/sim_flags.txt) -DLV_LAND66=1 -DLV_RD_LAND_W=1 -DLV_RD_LAND_NODECK=1 -DLV_RD_LAND_RAINW=1 -DLV_DL_LAND=1 -DLV_RD_LAND_SPREAD=${1}f -w tools/adv_land66/radmock7.cpp -o $2 -lz 2>&1 | grep -E "error" | head
