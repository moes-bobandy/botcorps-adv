#!/bin/bash
# pixel gate: every dump of every tools/livescan/scripts/*.txt (no devrec), HEAD sim vs REF sim, byte-exact
set -u; W=/workspace/cyd-hunt-ble-wt; T=/tmp/cydble/gate2; REF=/tmp/cydble/ref2
F="-DLV_RD_CHARGE=1 -DLV_RD_HUNT_METER=1 -DLV_RD_INFO_TOWER_PULL=1 -DLV_CYD17_PANEL_TERM=1 -DLV_C17_CTL=0 -DLV_CYD19_LOGBOT=1 -DLV_CYD27_LOGSUB=1 -DLV_CYD27_LOGSUB_B=1 -DLV_TPS_G2_ONLY=1 -DLV_CYD22_G2=1 -DLV_C22_VAR=6 -DLV_MOCK_MOGOTCHIBOT=1 -DLV_NO_BANNER_BACK=1"
rm -rf $T; mkdir -p $T
[ -d $REF ] || git -C $W worktree add --detach $REF bb44ae8 >/dev/null 2>&1
(cd $REF && g++ -O2 -std=gnu++17 -w $F -I/tmp/zinc -o $T/bin_ref tools/livescan/sim_live.cpp /usr/lib/x86_64-linux-gnu/libz.so.1) || exit 9
cp /tmp/cydble/sim_hunt $T/bin_new
S=$(cd $W/tools/livescan/scripts && grep -L devrec *.txt | grep -v -e ble_crowd -e hunt_arm | sed 's/\.txt$//')
tot=0; diff=0; nd=0
for s in $S; do for b in new ref; do mkdir -p $T/$b/$s; (cd $W && timeout 300 $T/bin_$b $W/tools/livescan/scripts/$s.txt $T/$b/$s > $T/$b/$s.log 2>&1; echo "exit=$?" >> $T/$b/$s.log); done
  for f in $T/ref/$s/*; do [ -f "$f" ] || continue; tot=$((tot+1)); n=$T/new/$s/$(basename $f); if ! cmp -s "$f" "$n"; then diff=$((diff+1)); echo "DIFF $s/$(basename $f)"; fi; done
  nn=$(ls $T/new/$s | wc -l); nr=$(ls $T/ref/$s | wc -l); [ $nn -ne $nr ] && echo "COUNT $s new=$nn ref=$nr"
  nd=$((nd+1)); done
echo "SCRIPTS=$nd FILES=$tot DIFF=$diff"
