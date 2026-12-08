#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# inclosure.sh <src.cpp>...: full include closure (clang -H) of each row; every rebuild/include header compared worktree v repo (overlay first)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32
for f in "$@"; do
  hs=$(clang++ -fsyntax-only -H -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $f 2>&1 | grep -E '^\.+ ' | awk '{print $2}' | sort -u)
  n=0; d=""; for h in $hs; do case $h in $A/HEADERS/*) rel=${h#$A/HEADERS/}; src=$h;; $W/rebuild/include/*) rel=${h#$W/rebuild/include/}; src=$h;; *) continue;; esac
    n=$((n+1)); cmp -s $src /home/user/FableDecomp/rebuild/include/$rel || d="$d $rel"; done
  echo "$(basename $f) headers=$n differing-from-repo:${d:- none}"
done
