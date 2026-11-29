#!/usr/bin/env bash
# setup489.sh: build the sandboxes NF489 runs repo tools from: work/rsroot and work/trk (symlinked repo dirs, COPIED catalog +
# oracles, so nothing a tool writes reaches the repo), work/fakeS (name_gate's $S), work/symcache (NF487's cache copied).
set -eu
: ${S:?}; W=$S/w22/agentNF491; R=/home/user/FableDecomp; mkdir -p $W/work; cd $W/work
for d in rsroot trk; do
  mkdir -p $d/rebuild/candidates
  for x in docs ghidra_out refs tools; do [ -e $d/$x ] || ln -s $R/$x $d/$x; done
  for x in $R/rebuild/*; do n=$(basename $x); case $n in build_candidates.ps1|candidates|oracles) ;; *) [ -e $d/rebuild/$n ] || ln -s $x $d/rebuild/$n;; esac; done
  [ -e $d/rebuild/candidates/manual ] || ln -s $R/rebuild/candidates/manual $d/rebuild/candidates/manual
  cp $R/rebuild/build_candidates.ps1 $d/rebuild/build_candidates.ps1
  [ -d $d/rebuild/oracles ] || cp -r $R/rebuild/oracles $d/rebuild/oracles
done
mkdir -p fakeS/wine/ng
[ -d symcache ] || cp -r $S/w22/agentNF489/work/symcache symcache
echo SETUP_OK
