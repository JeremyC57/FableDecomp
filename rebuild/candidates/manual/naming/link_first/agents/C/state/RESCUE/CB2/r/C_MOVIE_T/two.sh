# two.sh ROW.. : plain visible release (P) and SCOPED_MOVIE_PASS33 (S) for each row; sizes of the own function and of the two copies against retail
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_SCRIPTHANDLE_4; D=$L/r/C_MOVIE_T
for a in "$@"; do for v in P S; do
 python3 - $R/e/$a.cpp $D/e/$a.cpp $v <<'P'
import sys,re
t=open(sys.argv[1],encoding='latin-1').read(); v=sys.argv[3]
t=re.sub(r'(?m)^#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31\r?\n','',t); t=re.sub(r'(?m)^template\s*<>\s*CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer\(\);.*\n','',t)
if v=='S': i=t.index('#define '); t=t[:i]+'#define FABLE_RETAIL_SCOPED_MOVIE_PASS33\n'+t[i:]
open(sys.argv[2],'w',encoding='latin-1').write(t)
P
 timeout 90 bash $L/r/trn.sh C_MOVIE_T t_$a.$v.out $a >/dev/null 2>&1
 python3 $D/sz.py $a $v $D/t_$a.$v.out $D/e/$a.obj $R/e/$a.obj; done; done
