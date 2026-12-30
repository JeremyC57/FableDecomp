#!/bin/bash
# stubcheck.sh KIT...: an EMPTY stub of equiv_check.py (stubinc_equiv) with the name of a real header of the kit or of the head hides that header (gcc drops -I of a tree that is also -idirafter). Must print STUBS 0 before a build and before a gate
S=SCRATCH; R=/home/user/FableDecomp/rebuild/include; n=0; cd $S/stubinc_equiv || exit 1
for f in $(find . -type f -printf '%P\n'); do [ -f $R/$f ] && { echo "HIDES head $f"; n=$((n+1)); }; for K in $*; do for d in $S/lanes/*/in/$K/hdr $S/codex_review/kits/$K/stage/rebuild/include; do find $d -path "*${f##*/}" 2>/dev/null | grep -q . && { echo "HIDES $K $f"; n=$((n+1)); }; done; done; done; echo "STUBS $n"
