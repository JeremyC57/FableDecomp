#!/bin/bash
source $S/wine/env.sh
export FABLE_ROOT=$S/wt_p3_root LP=$S/link_probe2
cd $S/link_probe2
date '+%T build start'
nice -n 15 python3 build_objs.py 2 > build.log 2>&1 || { date '+%T build FAILED'; exit 1; }
date '+%T build done'
python3 coffscan.py obj coff.tsv && python3 mk_coffonly.py && python3 analyze.py coffonly --alias-out coffonly/alias.rsp && SELF=$LP/self.tsv python3 vft_alias.py obj coffonly/unresolved.tsv rows.tsv vft_alias.rsp vft_alias.tsv || { date '+%T analyze FAILED'; exit 1; }
date '+%T all done'
