#!/bin/bash
# post, then the three step-6b tests, on one hold of the shared worktree; the gate follows once the README has the results
cd /opt/fable_lane/p9_b4; while pgrep -f 'tools/bt.sh k_vc' > /dev/null; do sleep 5; done; grep -q BUILD_OK k_vc/runb.log || { echo VC_NOT_BUILT; exit 1; }
exec 9>wtree.lock; flock 9; source ../p9_b4.env; export B4_GONE=$PWD/k_vc/GONE.tsv; bash tools/post.sh $PWD/k_vc B_VECCLEAR_1 $PWD/k_vc/homes.txt > k_vc/post.log 2>&1; grep -v 'EQUAL LEAFEQ' k_vc/post.log | tail -5 | cut -c1-250
grep -q '^SD_DONE' k_vc/post.log && HAVE_WT=1 bash k_vc/reftest.sh > k_vc/reftest.log 2>&1; cat k_vc/reftest.log | cut -c1-400
