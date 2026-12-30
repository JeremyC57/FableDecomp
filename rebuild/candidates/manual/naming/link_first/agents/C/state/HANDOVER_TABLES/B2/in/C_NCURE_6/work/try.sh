# try.sh ROW FILE: trial with the row's flags, short print
f=$(bash SCRATCH/lanes/CB3/nc6/fl.sh $1); [ -z "$f" ] && f=$(cd SCRATCH/wt_cb3_t; python3 -c "
import re,sys;ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read();m=re.search(r\"CompilerFlags = '([^']*)'\",re.search(r\"Address = '$1'.*?\n    \}\",ps,re.S)[0]);print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))")
echo "== $1 $f"; bash SCRATCH/lanes/CB3/nc6/one.sh $1 $2 $f pk $3 | grep -v "NOADDR\|# leaf\|	EQ	\|^$" | cut -c1-230
