#!/usr/bin/env bash
# setup489.sh: build the sandboxes NF489 runs repo tools from: work/rsroot and work/trk (symlinked repo dirs, COPIED catalog +
# oracles, so nothing a tool writes reaches the repo), work/fakeS (name_gate's $S), work/symcache (NF487's cache copied).
set -eu
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; R=/home/user/FableDecomp; mkdir -p $W/work; cd $W/work
for d in rsroot trk; do
  mkdir -p $d/rebuild/candidates
  for x in docs ghidra_out refs tools; do [ -e $d/$x ] || ln -s $R/$x $d/$x; done
  for x in $R/rebuild/*; do n=$(basename $x); case $n in build_candidates.ps1|candidates|oracles) ;; *) [ -e $d/rebuild/$n ] || ln -s $x $d/rebuild/$n;; esac; done
  [ -e $d/rebuild/candidates/manual ] || ln -s $R/rebuild/candidates/manual $d/rebuild/candidates/manual
  cp $R/rebuild/build_candidates.ps1 $d/rebuild/build_candidates.ps1
  [ -d $d/rebuild/oracles ] || cp -r $R/rebuild/oracles $d/rebuild/oracles
done
mkdir -p fakeS/wine/ng
mkdir -p symcache
echo SETUP_OK
