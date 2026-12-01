#!/usr/bin/env bash
# landed.sh <tag> <addr>... : grade HEAD sources of landed rows (non-strict stock vland, no --land) into work/head/<tag>; objects stay there
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
P=$S/w22/wfm2/P1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
tag=$1; shift; mkdir -p $P/work/head
python3 -I $P/work/tools/mk_landed.py $P/work/head/$tag "$@"
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: skipped $tag"; exit 3; }
LANDVERIFY_WORK=$P/work/head/wd timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $P/work/head/${tag}_payload.json $P/work/head/${tag}_oracle.tsv --recheck-landed > $P/work/head/$tag.log 2>&1 < /dev/null
echo "$tag rc=$? $( [ -e $S/LANDING_IN_PROGRESS ] && echo LANDING_STARTED )"; grep -E "^[0-9a-f]{8} +[A-Z_]+ " $P/work/head/$tag.log | grep -v WARN | tr -s ' ' | cut -c1-90
