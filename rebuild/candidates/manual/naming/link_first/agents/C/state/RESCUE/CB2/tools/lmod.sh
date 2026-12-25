# lmod.sh KIT [RDIR] : A's shipping check (local_models.py) on the texts of a kit before its build: r/KIT/patch* on the text of HEAD -> r/KIT/lm/stage; result r/KIT/lmod.txt
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; R=$L/r/$K; cd $S/${TRE:-wt_cb2_g}; D=$R/lm; rm -rf "${R:?}/lm"; mkdir -p $D/stage
[ -f $R/rdir ] || echo "${2:?RDIR}" > $R/rdir
python3 $L/tools/rkpatch.py $R $(cat $R/rdir) > $D/p.patch || { echo "LMOD patch bad"; exit 1; }
for f in $(grep "^--- a/" $D/p.patch | sed 's/--- a.//'); do mkdir -p $D/stage/$(dirname $f); git show HEAD:$f > $D/stage/$f; done
(cd $D/stage; GIT_CEILING_DIRECTORIES=$D git apply $D/p.patch 2>/dev/null) || { echo "LMOD apply bad"; exit 1; }
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D > $R/lmod.txt; grep "^STOP\|^LOCAL" $R/lmod.txt | cut -c1-300
