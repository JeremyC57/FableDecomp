#!/bin/bash
# ov.sh OLD : rows and headers of the waiting kits that changed on origin/FullDecomp since commit OLD
B=LANEROOT/p9_b7; cd $B; git -C wt2 diff --name-only $1 origin/FullDecomp -- rebuild/src rebuild/include rebuild/tests rebuild/build_candidates.ps1 > tmpk/chg.txt; wc -l < tmpk/chg.txt
for k in k7ab k9m kfl khn kx k35s ksi kms kre kc2 kst kip ksm kcc kit7 kvt2 ko4 kss khl; do [ -f $k/A.txt ] || continue; for a in $(cat $k/A.txt); do grep -q "_$a\(_test\)\?\.cpp" tmpk/chg.txt && echo -n "$k:$a "; done; [ -f $k/headers.patch ] && for h in $(grep '^+++ b/' $k/headers.patch | sed 's#+++ b/##'); do grep -qx "$h" tmpk/chg.txt && echo -n "$k:$h "; done; done; echo
