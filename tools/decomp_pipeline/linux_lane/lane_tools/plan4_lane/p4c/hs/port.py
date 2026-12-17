# port.py ADDR BODYFILE [extra define ...] : rewrite the worktree row onto engine/CTCHeroStats.h
import sys,glob,os
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4c10'; H='/tmp/claude-0/s/998039617953/scratchpad/p4c/hs'
a=sys.argv[1]; f=glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
orig=f'{H}/{a}.orig'
if not os.path.exists(orig): open(orig,'w').write(open(f).read())
lines=open(orig).read().split('\n'); top=[]
for l in lines:
    if l.startswith('//'): top.append(l)
    elif l.startswith('#pragma optimize') and not top: continue
    else: break
extra=sys.argv[3:]
noper='noperso' in extra; extra=[e for e in extra if e not in ('noperso','late')]
defs=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTCHEROSTATS','FABLE_RETAIL_CTCHEROSTATS_SERIALISE','FABLE_RETAIL_CTCHEROSTATS_PERSONALITY']+[e for e in extra if not e.startswith('inc:')]
if noper: defs.remove('FABLE_RETAIL_CTCHEROSTATS_PERSONALITY')
defs=defs+['FABLE_RETAIL_STLP_VECTOR','FABLE_RETAIL_STLP_LIST']
incs=['stlport/fable_containers.h','stlport/fable_map.h','fable_string.h']+[e[4:] for e in extra if e.startswith('inc:')]+['engine/CTCHeroStats.h']
late='late' in sys.argv
P=['#pragma optimize("s", on)']
out=top+([] if late else P)+['#define '+d for d in defs]+['#include "%s"'%i for i in incs]+(P if late else [])+['']+open(sys.argv[2]).read().rstrip('\n').split('\n')
open(f,'w').write('\n'.join(out)+'\n'); print('wrote',f)
