#!/usr/bin/env bash
# link_hp2.sh: /FORCE link gates (link_dups.py) for the HP2 units and the Codex row, HEAD set v NEW set, plus the whole NEW set and a
# planted control (a second copy of the Codex row object). Objects: work/g/<kind>/<a>/wd/*/*/<a>/<a>.obj, definers work/def/<a>.obj.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF521
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$W/evidence/link; mkdir -p $O
o() { ls $W/work/g/$1/$2/wd/*/*/$2/$2.obj 2>/dev/null | head -1; }
L() { timeout 900 python3 -I -B $W/tools/link_dups.py $O "$@"; }
DEFS=$(ls $W/work/def/*.obj)
L surface $(o head0 009f2dc0) $(o head 009f3b00) $(o head 009f4330) $(o head 009f40a0) $(o head 009f4360) -- \
          $(o sl 009f2dc0) $(o head 009f3b00) $(o head 009f4330) $(o head 009f40a0) $(o head 009f4360) > $O/surface.txt 2>&1
L volume $(o head0 00a67410) $(o head0 00a67860) $(o head0 00a67950) $(o head0 00a67a20) -- \
         $(o sl 00a67410) $(o head0 00a67860) $(o head0 00a67950) $(o head0 00a67a20) > $O/volume.txt 2>&1
L setaspaused $(o head0 0049d8f0) $(o head0 004a2f10) $(o head0 004a5a40) $(o head 004a3740) $(o head0 0049f3f0) $(o head0 00c1c620) -- \
              $(o sl 0049d8f0) $(o new02 004a2f10) $(o new02 004a5a40) $(o new2 004a3740) $(o new02 0049f3f0) $(o head0 00c1c620) > $O/setaspaused.txt 2>&1
L codex $(o codex2 00850a80) $DEFS $(o head0 0042af3c) $(o head0 006d3ef0) $(o head0 005da300) -- \
        $(o codex2 00850a80) $DEFS $(o sl 0042af3c) $(o sl 006d3ef0) $(o sl 005da300) > $O/codex.txt 2>&1
ALL="$(o sl 009f2dc0) $(o head 009f3b00) $(o head 009f4330) $(o head 009f40a0) $(o head 009f4360) $(o sl 00a67410) $(o head0 00a67860) $(o head0 00a67950) $(o head0 00a67a20) $(o sl 0049d8f0) $(o new02 004a2f10) $(o new02 004a5a40) $(o new2 004a3740) $(o new02 0049f3f0) $(o head0 00c1c620) $(o codex2 00850a80) $DEFS $(o sl 0042af3c) $(o sl 006d3ef0) $(o sl 005da300)"
mkdir -p $W/work/plant; cp $(o codex2 00850a80) $W/work/plant/00850a80_copy.obj
L whole $ALL -- $ALL $W/work/plant/00850a80_copy.obj > $O/whole.txt 2>&1
echo LINKDONE > $W/work/link.done
