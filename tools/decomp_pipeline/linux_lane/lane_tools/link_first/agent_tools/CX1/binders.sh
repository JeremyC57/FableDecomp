#!/bin/bash
# binders.sh ADDR... : every reloc_bindings spelling of the target at the fetched tip (with its witness) and every census-cache row that binds the
# target (object truth; the cache keeps old source versions too, so a listed row may already be respelt)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh
git -C $W show origin/FullDecomp:rebuild/oracles/reloc_bindings.tsv > $S/p9_cx1/w/rb_tip.tsv
for a in "$@"; do echo "== $a"; awk -F'\t' -v a=$a '$2==a{print "  table  " $3 "  " $1}' $S/p9_cx1/w/rb_tip.tsv | cut -c1-200
  echo "  census: $(grep -rlP "\t$a$" $FABLE_CENSUS_CACHE 2>/dev/null | xargs -r -n1 basename | cut -d. -f1 | sort -u | tr '\n' ' ')"; done
