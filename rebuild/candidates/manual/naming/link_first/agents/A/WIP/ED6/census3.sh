#!/bin/bash
# census3.sh LIST : nc/census.sh's measurement for the rows of LIST that have no entry in census/cache for HEAD's text, in 3 parts side by side, repeated until none is left (4 rounds at most). Only measures.
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; D=$S/lanes/ED2/cen; mkdir -p $D
miss() { python3 - $1 <<'P'
import os,sys,hashlib,subprocess
S=os.environ['S']; os.chdir(S+'/wt_ed2'); C={e.name for e in os.scandir(S+'/census/cache')}; F={f[-12:-4]:f for f in subprocess.check_output(['git','ls-files','rebuild/src/compiled'],text=True).split()}
print('\n'.join(a for a in open(sys.argv[1]).read().split() if a in F and '%s.%s.tsv'%(a,hashlib.sha1(open(F[a],'rb').read()).hexdigest()) not in C))
P
}
cd $S/wt_ed2; [ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "tree not clean"; exit 1; }
source $S/wine/env.sh >/dev/null; export S FABLE_ROOT=$S/wt_ed2 WINEPREFIX=$S/wine/prefix2 FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$S/census/ovr.json PYTHONDONTWRITEBYTECODE=1
for r in 1 2 3 4; do miss $1 > $D/left; n=$(grep -c . $D/left); echo "round $r: $n without an entry $(date +%H:%M:%S)"; [ $n = 0 ] && break
 rm -f $D/p.*; split -n r/3 -d $D/left $D/p.; for i in 0 1 2; do [ -s $D/p.0$i ] && CENSUS_TAG=ed6$i$$- timeout 1700 nice -n 10 python3 $S/census/drv.py 0 1 $D/p.0$i > $D/log.$i 2>&1 & done; wait; done; echo "CENSUS END"
