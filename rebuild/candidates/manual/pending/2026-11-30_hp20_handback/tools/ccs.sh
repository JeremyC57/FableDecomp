#!/usr/bin/env bash
# ccs.sh <root:head|new> <outdir> <src>=<addr> ...: compile scratch / candidate sources with VC7.1 (ccl.py) and each address's catalog
# CompilerFlags beyond /O2 /Oy /W3, through work/root_<root>. Sequential, one job; writes <outdir>/<name>.obj/.log and <outdir>/cc.done.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP20
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
R=$1; O=$2; shift 2; mkdir -p $O
for x in "$@"; do src=${x%%=*}; a=${x##*=}; n=$(basename $src .cpp)
  fl=$(awk -F'\t' -v a=$a '$1==a{print $5}' $A/work/cat.tsv | tr ' ' '\n' | grep -v -x -e /O2 -e /Oy -e /W3 | tr '\n' ' ')
  FABLE_ROOT=$A/work/root_$R timeout 900 python3 -I -B $A/tools/ccl.py $src $O/$n.obj $fl > $O/$n.log 2>&1
  echo "$n $(head -1 $O/$n.log) flags=[$fl]" >> $O/cc.done
done
echo CCDONE >> $O/cc.done
