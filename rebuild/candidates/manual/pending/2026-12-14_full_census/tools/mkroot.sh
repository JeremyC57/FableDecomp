#!/bin/bash
# mkroot.sh <dir> : a tracker root that shares the worktree but owns copies of reloc_bindings.tsv and self_symbols.tsv
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/wt_census; D=$1
rm -rf $D; mkdir -p $D/rebuild/oracles $D/rebuild/candidates/manual
for x in tools ghidra_out docs refs; do ln -s $W/$x $D/$x; done
for x in $W/rebuild/*; do b=$(basename $x); [ $b = oracles ] || [ $b = candidates ] || ln -s $x $D/rebuild/$b; done
for x in $W/rebuild/candidates/*; do b=$(basename $x); [ $b = manual ] || ln -s $x $D/rebuild/candidates/$b; done
for x in $W/rebuild/candidates/manual/*; do ln -s $x $D/rebuild/candidates/manual/$(basename $x); done
for x in $W/rebuild/oracles/*; do b=$(basename $x); case $b in reloc_bindings.tsv|self_symbols.tsv) cp $x $D/rebuild/oracles/$b;; *) ln -s $x $D/rebuild/oracles/$b;; esac; done
