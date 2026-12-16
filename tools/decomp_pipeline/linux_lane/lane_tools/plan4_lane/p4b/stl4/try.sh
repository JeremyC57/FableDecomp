#!/bin/bash
# try.sh ADDR... : for each binder try defsets A, C, B, D; stop at the first LEAFEQ PASS with gainedNEQ 0; log to res/ADDR.txt
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/p4b/stl4; mkdir -p res
for a in "$@"; do
  for d in A C B D; do
    T=40 ./run.sh $a AUTO $d > res/$a.$d.txt 2>&1
    if grep -q "LEAFEQ PASS" res/$a.$d.txt && grep -q "gainedNEQ 0" res/$a.$d.txt; then cp port/$a.cpp port/$a.$d.ok.cpp; break; fi
  done
  echo "$a $d $(grep -o 'LEAFEQ [A-Z]*' res/$a.$d.txt | head -1) $(grep -o 'gainedNEQ [0-9]*' res/$a.$d.txt) $(grep '^R7' res/$a.$d.txt | tr '\n' ';' | cut -c1-200)"
done
