"""sigck.py KIT [obj]: signature check (BUILDER_BRIEF.md, last line): new names of in/KIT/HAND.tsv (obj: also of the built objects) that stand in no PDB name set,
with the PDB names of the same function and class part (up to the access letters)."""
import sys,os,csv,re
L=os.environ['L']; G=os.environ['W']+'/ghidra_out/'; PDB=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    PDB|={t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1] in '?_@'}
def stem(n):
    if n[:1]!='?': return None
    # qualified name ends at the first '@@' outside template brackets: walk ?$..@@ depth
    i=1; d=0
    while i<len(n)-1:
        if n[i:i+2]=='?$': d+=1; i+=2; continue
        if n[i:i+2]=='@@' and d==0: return n[:i+2]
        if n[i]=='@' and n[i-1]=='@' and d>0: d-=1
        i+=1
    return n
ST={}
for n in PDB: ST.setdefault(stem(n),[]).append(n)
K=sys.argv[1]; C=set()
for r in csv.reader(open(f'{L}/in/{K}/HAND.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if len(r)>3 and r[0]!='owner': C.add((r[3],r[2]))
if 'obj' in sys.argv:
    sys.path[:0]=[L+'/tools']; import dcobj; C|={(a,n) for a,_,_,n in dcobj.pairs(K)}
no=0
for t,n in sorted(C):
    if n in PDB: continue
    no+=1; s=ST.get(stem(n),[]); print('LOOK' if s else 'in no set',t,n[:200],'| PDB:' if s else '',' '.join(s[:4])[:400])
print('==',K,len(C),'new names,',no,'in no PDB set')
