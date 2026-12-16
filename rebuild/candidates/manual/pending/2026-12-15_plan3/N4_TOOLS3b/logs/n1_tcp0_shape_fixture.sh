#!/bin/bash
# N4_TOOLS3b fixture (the real route to "the kit changes an outside copy"): a same-path replace of the parent 0x009041A0 (owner) whose
# non-owner thin row 0x00593666 (step 4 regrades it) emits a pick-any copy of 0x004D6915's self ??_G?$CIntelligentPointer@VCThingCreatureBase.
# The replace adds `#pragma optimize("y", off)` after the parent's last `#pragma optimize("s", on)` (line 128). strongdef_check runs standalone with --selves (the state after gate step 1:
# the staged text in the tree, the owner's object in OUT/lv). MODE=control runs the same without the change. Restores the tree.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; source $S/wine/env.sh >/dev/null 2>&1
WT=${WT:-$S/wt_tools2}; PK=${PK:-$S/tools3/pk3b}; MODE=${1:-fixture}; O=$S/tools3/t3b/$MODE; rm -rf $O; mkdir -p $O/kit $O/out
export FABLE_ROOT=$WT W=$WT ORPHAN_JOBS=2; cd $WT; echo "FABLE_ROOT=$FABLE_ROOT mode=$MODE tip=$(git rev-parse --short HEAD)"
git reset -q --hard; git clean -fdq rebuild tools ghidra_out
cp $PK/strongdef_check.py $PK/orphan_check.py tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/ && echo "overlay: strongdef_check.py + orphan_check.py"
P=rebuild/src/compiled/00/90/CScriptGameResourceObjectScriptedThing_StopFollowingThing_009041a0.cpp
printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' > $O/kit/FILES.tsv; printf 'address\tleaf\n009041a0\t-\n' > $O/kit/OWNERS.tsv
if [ $MODE = fixture ]; then
  mkdir -p $O/kit/stage/$(dirname $P); awk 'NR==128 && /^#pragma optimize\("s", on\)$/ {print; print "#pragma optimize(\"y\", off)"; next} {print}' $P > $O/kit/stage/$P
  printf '%s\t%s\t%s\t%s\treplace\t%s\n' $P $(sha1sum $O/kit/stage/$P | cut -c1-40) $(wc -l < $O/kit/stage/$P) $O/kit/stage/$P $(sha1sum $P | cut -c1-40) >> $O/kit/FILES.tsv
  cp $O/kit/stage/$P $P; echo "applied the replace (pragma dropped): $(git diff --stat -- $P | tail -1)"
fi
git show HEAD:$P > $O/head_owner.cpp; cp $P $O/now_owner.cpp; cp $O/head_owner.cpp $P
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $P $O/out/own_head/009041a0.obj > $O/cc_owner_head.log 2>&1; echo "owner HEAD object: $?"
cp $O/now_owner.cpp $P
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $P $O/out/lv/00/90/009041a0/009041a0.obj > $O/cc_owner.log 2>&1; echo "owner object: $?"
printf '004d6915\t??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z\n' > $O/selves.txt
CENSUS_CACHE=$S/census/cache nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py $O/kit $O/out --selves $O/selves.txt 009041a0; echo "EXIT $?"
grep -c . $O/out/STRONGDEF.txt; cut -f1 $O/out/STRONGDEF.txt | sort | uniq -c; grep -i '00593666' $O/out/STRONGDEF.txt | cut -c1-400
git reset -q --hard; git clean -fdq rebuild tools ghidra_out; git status --porcelain | head -2
