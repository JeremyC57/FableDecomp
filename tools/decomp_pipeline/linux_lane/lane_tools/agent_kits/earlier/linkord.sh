#!/bin/bash
# linkord.sh <label> <obj>...: real VC7.1 3077 link.exe /dll /noentry /nodefaultlib /force:unresolved /map of the objects IN THE ORDER GIVEN
# (copied as 01_x.obj, 02_y.obj ... and passed explicitly); prints LNK2005 lines, the unresolved count, and leaves t.dll / t.map in the dir.
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; L=$1; shift; D=$A/x/lk_$L; rm -rf $D; mkdir -p $D; i=0; list=""
for o in "$@"; do i=$((i+1)); n=$(printf "%02d_%s" $i $(basename $o)); cp $o $D/$n; list="$list $n"; done
cd $D; unset LINK
out=$(timeout 300 wine $FABLE_VC71/bin/link.exe /nologo /dll /noentry /nodefaultlib /force:unresolved /opt:noref /opt:noicf /map:t.map /out:t.dll $list 2>&1 | tr -d '\r')
echo "== $L: link.exe (VC7.1 3077) /dll /noentry /nodefaultlib /force:unresolved /opt:noref /opt:noicf /map, order:$list"
echo "$out" | grep -v "LNK2001\|LNK2019" | grep -v 'warning LNK4088\|^$'; echo "LNK2001 unresolved: $(echo "$out" | grep -c LNK2001)"
