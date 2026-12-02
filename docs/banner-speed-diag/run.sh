#!/bin/bash
# usage: run.sh REF TAG  (every scen/*.txt on sim built from REF -> out/TAG/<scene>/<scene>.dev.txt; rgb dumps deleted; HOST SIM ONLY)
cd /workspace/banner-lag-diag; r=$1; t=$2
for f in scen/*.txt; do n=$(basename $f .txt); mkdir -p out/$t/$n
 (cd $r && SIM_DEV_K=120.7 ../sim_$r ../$f ../out/$t/$n > ../out/$t/$n/log.txt 2>&1); rm -f out/$t/$n/*.rgb; done
