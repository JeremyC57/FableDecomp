#!/bin/bash
# patchmodels.sh KIT...: local_models.py on a kit that exists only as k/KIT.patch (stage made with a private index from origin/FullDecomp-C)
cd $L/headtree
for k in "$@"; do D=$L/pm/$k; rm -rf "${D:?}"; mkdir -p $D/stage; export GIT_INDEX_FILE=$L/pm/$k.idx; git read-tree ${BASEREF:-origin/FullDecomp-C}; git apply --cached $L/k/$k.patch || echo "$k: patch does not apply"
 git diff --cached --name-only ${BASEREF:-origin/FullDecomp-C} | git checkout-index --stdin --prefix=$D/stage/; unset GIT_INDEX_FILE
 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D | cut -c1-230; rm -f $L/pm/$k.idx; done
