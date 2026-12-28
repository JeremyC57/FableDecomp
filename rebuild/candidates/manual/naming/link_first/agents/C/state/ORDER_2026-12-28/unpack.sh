#!/bin/bash
# unpack.sh SCRATCH: puts the order of 28 December into SCRATCH/tmp1/ (SCRATCH = the scratch folder that holds wt_coord) and sets the paths of its scripts. cps/env.sh stays the one of this machine.
set -e; cd "$(dirname "$(readlink -f "$0")")"; sha256sum -c --quiet sha256.txt; D=$(readlink -f "$1"); [ -d "$D/wt_coord" ] || { echo "no wt_coord in $D"; exit 1; }
[ -e "$D/tmp1/ord" ] && { echo "$D/tmp1/ord exists: move it away first"; exit 1; }
mkdir -p "$D/tmp1/ord"; for f in tmp1/cp/mech.py tmp1/cp/ALL_WRONG.tsv tmp1/cp/THIN_HOSTS.tsv; do [ -e "$D/$f" ] && X="$X --exclude=$f"; done
cat ord_m2.tar.xz.part* | tar xJ -C "$D" --no-same-owner $X
grep -rlF "/tmp/claude-0/s/912842151751/scratchpad" "$D/tmp1/ord" --include=*.py --include=*.sh | xargs -r sed -i "s|/tmp/claude-0/s/912842151751/scratchpad|$D|g"; echo "done: $D/tmp1/ord"
