#!/bin/bash
# patchmodels.sh KIT...: local_models.py on a kit that exists only as k/KIT.patch (stage made with a private index from BASEREF + the kits of k/KIT/base.lst)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd ${TT:-$S/wt_cb4_t}
nh(){ [ -f $L/k/$1/newhdr.txt ] || return 0; read -r -a q < $L/k/$1/newhdr.txt; for h in "${q[@]:1}"; do git update-index --add --cacheinfo 100644,$(git hash-object -w ${q[0]}/$h),rebuild/include/$h; done; }
for k in "$@"; do D=$L/pm/pmod_$k; rm -rf "${D:?}"; mkdir -p $D/stage; export GIT_INDEX_FILE=$L/pm/$k.idx; git read-tree ${BASEREF:-origin/FullDecomp-C}
 for b in $(cat $L/k/$k/base.lst 2>/dev/null); do git apply --cached --whitespace=nowarn $L/k/$b.patch || echo "$k: base $b does not apply"; nh $b; done; nh $k; T=$(git write-tree)
 git apply --cached --whitespace=nowarn $L/k/$k.patch || echo "$k: patch does not apply"
 git diff --cached --name-only $T | git checkout-index --stdin --prefix=$D/stage/; unset GIT_INDEX_FILE
 python3 $W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D | cut -c1-230; rm -f $L/pm/$k.idx; rm -rf "${D:?}"; done
