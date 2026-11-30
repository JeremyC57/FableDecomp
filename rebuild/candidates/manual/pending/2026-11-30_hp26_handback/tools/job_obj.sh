#!/usr/bin/env bash
# job_obj.sh <outdir> <overlay|-> <addr>=<src> ...: compile-only VC7.1 objects (ccl.py, /O2 /Oy /W3 + row defines + catalog flags none here),
# one at a time, timeout 900 each; FABLE_HDR_OVERLAY only when <overlay> is not "-" (new side).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$S/w22/agentHP26
O=$1; OV=$2; shift 2; mkdir -p $O
[ "$OV" != "-" ] && export FABLE_HDR_OVERLAY=$OV
for x in "$@"; do a=${x%%=*}; s=${x#*=}; timeout 900 python3 -I -B $W/tools/ccl.py $s $O/$a.obj > $O/$a.log 2>&1; echo "$a $(head -1 $O/$a.log)" >> $O/done.txt; done
echo ALLDONE >> $O/done.txt
