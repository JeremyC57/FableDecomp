"""dircheck.py KIT [obj]: direction check of changed names (rule of CB2, BUILDER_BRIEF.md) against the three PDB name sets.
Default: in/KIT/HAND.tsv (owner old new target). obj: also the relocation names of the built head and new objects in b/KIT/_work/obj."""
import sys,os,csv,glob
L=os.environ['L']; G=os.environ['W']+'/ghidra_out/'
PDB=[]
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    PDB.append({t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'})
sets=lambda n:''.join('RWD'[i] if n in s else '-' for i,s in enumerate(PDB))
K=sys.argv[1]; C=set()
for f in (f'{L}/in/{K}/HAND.tsv',):
    if os.path.exists(f):
        for r in csv.reader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE):
            if len(r)>3 and r[0]!='owner' and r[1]!=r[2]: C.add((r[0],r[3],r[1],r[2]))
if 'obj' in sys.argv:
    sys.path[:0]=[L+'/tools']
    import dcobj
    C|=dcobj.pairs(K)
c={}
for a,t,o,n in sorted(C):
    so,sn=sets(o),sets(n); k=('old in PDB' if so!='---' else 'old not')+' / '+('new in PDB' if sn!='---' else 'new not'); c[k]=c.get(k,0)+1
    if so!='---' and sn=='---': print('WRONG WAY?',a,'->',t,so,o[:170],'=>',n[:170])
    elif so!='---': print('both',a,'->',t,so,o[:150],'=>',sn,n[:150])
    elif sn=='---': print('neither',a,'->',t,o[:150],'=>',n[:150])
print('==',K,len(C),'changes',c)
