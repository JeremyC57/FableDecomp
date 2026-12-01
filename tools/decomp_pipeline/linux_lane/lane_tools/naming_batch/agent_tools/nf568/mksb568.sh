#!/usr/bin/env bash
# mksb568.sh <name>: a fresh tracker sandbox work/<name> (setup489's layout: symlinked repo dirs, COPIED catalog + oracles) WITHOUT
# rebuild/src, for trkov568.py to overlay. Refuses an existing directory.
set -eu
W=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568; R=/home/user/FableDecomp; d=$W/work/$1
[ -e $d ] && { echo "exists $d"; exit 1; }
mkdir -p $d/rebuild/candidates
for x in docs ghidra_out refs tools; do ln -sfn $R/$x $d/$x; done
for x in $R/rebuild/*; do n=$(basename $x); case $n in build_candidates.ps1|candidates|oracles|src) ;; *) ln -sfn $x $d/rebuild/$n;; esac; done
ln -sfn $R/rebuild/candidates/manual $d/rebuild/candidates/manual
cp $R/rebuild/build_candidates.ps1 $d/rebuild/build_candidates.ps1
cp -r $R/rebuild/oracles $d/rebuild/oracles
echo SB_OK $d
