"""pkdok.py KIT : may go.sh pass copychk's 'COPIES DIFFERENT, NEW n'? Only when the NEWDIFF lines (row, symbol) and the lines of r/KIT/PKD.tsv (row, symbol, emitter) are the same set and every copy is unused.
The builder (respell_batch --pk-debt) and gate step 5 then prove each copy identical to the emitter's. No PKD.tsv: only n = 0 passes. (CB2, 2026-12-27, C_PGUIDEF_1)
The same terms hold for lines of extra/KIT/DIFFCOPY_REF.tsv (home, row, symbol, reason) that main accepted by name (main, 2026-12-28, C_ALIVESLOT_1): row and symbol as in the NEWDIFF line, and its home among the homes of that line."""
import sys,re,os
K=sys.argv[1]; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%K; t=open(R+'copychk.txt').read()
m=re.search(r'COPIES DIFFERENT, NEW (\d+)$',t,re.M)
if not m: sys.exit('PKDOK no count line')
N=set(); H={}; bad=[]; c=0
for l in t.split('\n'):
    if l.startswith(('NEWDIFF','OPEN COPY')):   # OPEN COPY: copychk's word for a new copy that DIFFCOPY_REF.tsv names
        c+=l.startswith('NEWDIFF'); q=re.split(r'\t|(?<=NEWDIFF) |(?<=OPEN COPY) ',l); a=q[1]; s=[x for x in q if x.startswith('?')]
        if len(s)!=1: bad.append('symbol not read: '+l[:120]); continue
        N.add((a,s[0])); H[a,s[0]]=l
        if 'unused' not in q: bad.append('used copy: '+l[:160])
P=set()
if os.path.exists(R+'PKD.tsv'): P={tuple(l.split('\t')[:2]) for l in open(R+'PKD.tsv').read().splitlines() if l.strip()}
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/extra/%s/DIFFCOPY_REF.tsv'%K
if os.path.exists(D):
    for l in open(D).read().splitlines()[1:]:
        if not l.strip(): continue
        h,r,y=l.split('\t')[:3]
        if (r,y) in P: bad.append('named twice: %s %s'%(r,y))
        P.add((r,y))
        if (r,y) in H and h not in H[r,y]: bad.append('home %s not in the line of %s %s'%(h,r,y))
if c!=int(m[1]): bad.append('%d NEWDIFF lines for a count of %s'%(c,m[1]))
bad+=['not in PKD.tsv or DIFFCOPY_REF.tsv: %s %s'%x for x in sorted(N-P)]+['PKD.tsv or DIFFCOPY_REF.tsv line without a new copy: %s %s'%x for x in sorted(P-N)]
print('\n'.join(['PKDOK STOP '+b for b in bad]) if bad else 'PKDOK %s new copies %d, all in PKD.tsv or DIFFCOPY_REF.tsv'%(K,len(N))); sys.exit(bool(bad))
