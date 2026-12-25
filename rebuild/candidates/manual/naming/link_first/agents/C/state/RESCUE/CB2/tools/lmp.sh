# lmp.sh PATCH.. : local_models.py on the texts of queue kits that are one patch ($L/NAME.patch) on origin/FullDecomp-C; compiles nothing
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; cd $S/wt_cb2_g
for k in "$@"; do D=$L/lmp_$k; rm -rf "${L:?}/lmp_$k"; mkdir -p $D/stage
for f in $(grep -E "^(---|\+\+\+) [ab]/" $L/$k.patch | sed 's/^.* [ab].//' | sort -u); do mkdir -p $D/stage/$(dirname $f); git show origin/FullDecomp-C:$f > $D/stage/$f 2>/dev/null || rm -f $D/stage/$f; done
(cd $D/stage; GIT_CEILING_DIRECTORIES=$D git apply $L/$k.patch) || { echo "$k: patch bad"; continue; }
echo "== $k"; python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D 2>&1 | grep -E "^STOP|^LOCAL|REVIEW" | cut -c1-300; rm -rf "${L:?}/lmp_$k"; done
