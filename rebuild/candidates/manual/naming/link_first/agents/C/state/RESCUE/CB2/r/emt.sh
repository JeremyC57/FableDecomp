# emt.sh KIT ROW OLD NEW : trial of one text change in a row, prints EQUAL and the IsStillRunnable symbol kinds
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
python3 - "$1" "$2" "$3" "$4" <<'P'
import sys
p='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/e/%s.cpp'%tuple(sys.argv[1:3]); t=open(p,encoding='latin-1').read(); assert t.count(sys.argv[3])==1,t.count(sys.argv[3]); open(p,'w',encoding='latin-1').write(t.replace(sys.argv[3],sys.argv[4]))
P
bash $L/r/trn.sh $1 try63.out $2; grep "EQUAL\|DIFF\|COMP\|error" $L/r/$1/try63.out | cut -c1-200
python3 - "$1" "$2" <<'P'
import sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; src=open(L+'selfdef.py').read(); i=src.index('def kinds'); j=src.index('hs={}'); ns={}
exec('import os,struct\n'+src[i:j],ns); print({n[:60]:v for n,v in ns['kinds'](L+'%s/e/%s.obj'%tuple(sys.argv[1:3])).items() if v=='strong' or 'StillRun' in n})
P
