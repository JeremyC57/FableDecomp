"""pkdok.py KIT : may go.sh pass copychk's 'COPIES DIFFERENT, NEW n'? Only when the NEWDIFF lines (row, symbol) and the lines of r/KIT/PKD.tsv (row, symbol, emitter) are the same set and every copy is unused.
The builder (respell_batch --pk-debt) and gate step 5 then prove each copy identical to the emitter's. No PKD.tsv: only n = 0 passes. (CB2, 2026-12-27, C_PGUIDEF_1)"""
import sys,re,os
K=sys.argv[1]; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%K; t=open(R+'copychk.txt').read()
m=re.search(r'COPIES DIFFERENT, NEW (\d+)$',t,re.M)
if not m: sys.exit('PKDOK no count line')
N=set(); bad=[]
for l in t.split('\n'):
    if l.startswith('NEWDIFF'):
        q=re.split(r'\t|(?<=NEWDIFF) ',l); a=q[1]; s=[x for x in q if x.startswith('?')]
        if len(s)!=1: bad.append('symbol not read: '+l[:120]); continue
        N.add((a,s[0]))
        if 'unused' not in q: bad.append('used copy: '+l[:160])
P=set()
if os.path.exists(R+'PKD.tsv'): P={tuple(l.split('\t')[:2]) for l in open(R+'PKD.tsv').read().splitlines() if l.strip()}
if len(N)!=int(m[1]): bad.append('%d NEWDIFF lines for a count of %s'%(len(N),m[1]))
bad+=['not in PKD.tsv: %s %s'%x for x in sorted(N-P)]+['PKD.tsv line without a new copy: %s %s'%x for x in sorted(P-N)]
print('\n'.join(['PKDOK STOP '+b for b in bad]) if bad else 'PKDOK %s new copies %d, all in PKD.tsv'%(K,len(N))); sys.exit(bool(bad))
