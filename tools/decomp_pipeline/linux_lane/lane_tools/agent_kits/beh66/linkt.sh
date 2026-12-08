#!/bin/bash
# linkt.sh <label> obj...: real VC7.1 link.exe /dll /noentry /nodefaultlib /force:unresolved of the objects; LNK2005 lines kept, LNK2001 counted
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
L=$1; shift; D=$A/scratch/lk_$L; rm -rf $D; mkdir -p $D; for o in "$@"; do cp $o $D/; done; cd $D; unset LINK
out=$(timeout 300 wine $FABLE_VC71/bin/link.exe /nologo /dll /noentry /nodefaultlib /force:unresolved /out:t.dll *.obj 2>&1 | tr -d '\r')
echo "== $L (link.exe VC7.1 3077 /dll /noentry /nodefaultlib /force:unresolved; LNK2001 lines counted, not listed)"
echo "$out" | grep -v "LNK2001\|LNK2019" | grep -v 'warning LNK4088\|^$'; echo "LNK2001 unresolved: $(echo "$out" | grep -c LNK2001)"; cd $A; rm -rf $D
