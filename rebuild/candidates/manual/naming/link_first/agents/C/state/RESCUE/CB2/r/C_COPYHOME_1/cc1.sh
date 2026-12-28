# cc1.sh ROW [SRC OUT] : compile a row's HEAD text (or SRC) with its catalog flags into v/OUT.obj
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_COPYHOME_1; . $L/e.sh; cd $S/wt_cb2_h; a=$1; f=$(grep "_$a.cpp$" $L/r/files.txt | head -1); b=$(python3 - $a <<'P'
import sys,re
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); i=t.index("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1].split() if m else []) if x not in('/O2','/Oy','/W3')))
P
); python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py ${2:-$f} $R/v/${3:-$a}.obj $b $4 $5 -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep -v "^rc=0" | head -5
