# leftn.py KIT FILE: replaces the lines of FILE's addresses in LEFT.tsv of the kit (and b/KIT) by FILE's lines
import sys,os
K,F=sys.argv[1:]; N=[l.rstrip('\n') for l in open(F) if l.strip()]; A={l[:8] for l in N}
for d in(os.environ['KITS']+'/'+K,os.environ['L']+'/b/'+K):
    p=d+'/LEFT.tsv'; T=open(p).read().splitlines() if os.path.exists(p) else ['owner\ttarget\tX\tP\treason']
    open(p,'w').write('\n'.join([T[0]]+N+[l for l in T[1:] if l[:8] not in A])+'\n'); print(p,len(N))
