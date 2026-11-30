#!/usr/bin/env bash
# drectve517.sh <b> <addr...>: the .drectve section of each row's HEAD (work/wd_<b>h) v new (work/wd_<b>n) object: EQUAL / DIFF (llvm-objdump -s); no bytes written.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523; b=$1; shift
for a in "$@"; do h=$W/work/wd_${b}h/${a:0:2}/${a:2:2}/$a/$a.obj; n=$W/work/wd_${b}n/${a:0:2}/${a:2:2}/$a/$a.obj
  x=$(llvm-objdump -s -j .drectve $h 2>/dev/null | tail -n +4 | md5sum); y=$(llvm-objdump -s -j .drectve $n 2>/dev/null | tail -n +4 | md5sum)
  c=$(llvm-objdump -s -j .drectve $n 2>/dev/null | tail -n +4 | wc -l); [ "$x" = "$y" ] && echo "$b $a drectve EQUAL ($c dump lines)" || echo "$b $a drectve DIFF"; done
