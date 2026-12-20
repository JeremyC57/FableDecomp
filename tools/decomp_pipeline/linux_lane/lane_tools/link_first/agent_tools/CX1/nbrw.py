#!/usr/bin/env python3
# nbrw.py RETAIL FABLEWIN [n]: neighbours in the FableWin name list around FABLEWIN and self_symbols (tip) around RETAIL
import sys,bisect,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_cx1'
r=int(sys.argv[1],16); e=int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 4
def load(lines,ai=0,ni=1):
    o=[]
    for l in lines:
        p=l.rstrip('\n').split('\t')
        try: o.append((int(p[ai],16),p[ni]))
        except Exception: pass
    return sorted(o)
fw=load(open(W+'/ghidra_out/fablewin_pdb_names.tsv',errors='replace'))
ss=load(subprocess.run(['git','-C',W,'show','origin/FullDecomp:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True).stdout.splitlines())
for nm,L,x in (('-- FableWin',fw,e),('-- retail selves',ss,r)):
    i=bisect.bisect_left(L,(x,'')); print(nm)
    for a,s in L[max(0,i-n):i+n+1]: print(('>' if a==x else ' ')+'%08x %s'%(a,s[:150]))
