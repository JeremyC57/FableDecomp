"""access.py : names in the kit's new objects that a PDB name set has with another access letter only (private / protected / public, same kind), and whether HEAD's object has the same one."""
import re,glob,os,subprocess,collections
KD=os.environ['KITS']+'/C_NCURE_14/'; G=[set('AIQ'),set('BJR'),set('CKS'),set('DLT'),set('EMU'),set('FNV')]
def key(s):
    if not s.startswith('?') or '?A0x' in s: return None
    # the access letter of a member function: the letter behind the @@ that is followed by a calling convention
    for m in re.finditer(r'@@([A-V])(?=[ABCDEFGHIJ]?[AEGI][^@]*)',s):
        l=m[1]; g=next((i for i,x in enumerate(G) if l in x),None)
        if g is not None: return s[:m.start(1)]+'#%d'%g+s[m.end(1):]
pdb=collections.defaultdict(set)
for f in glob.glob('ghidra_out/*names*.tsv'):
    for l in open(f,errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('?'):
                k=key(x)
                if k: pdb[k].add(x)
print('pdb keys',len(pdb)); R=collections.defaultdict(set); tot=set()
def nm(o): return {l.split()[-1] for l in subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout.splitlines() if l.strip()}
for a in open(KD+'rows.txt').read().split():
    n=nm(KD+'_work/obj/%s.new.obj'%a); h=nm(KD+'_work/obj/%s.head.obj'%a)
    for s in n:
        k=key(s)
        if k and k in pdb:
            tot.add(s)
            if s not in pdb[k]: R[(s,' '.join(sorted(pdb[k])))].add((a,'HEAD' if s in h else 'NEW'))
print('names compared',len(tot),'with another letter',len(R))
for (s,p),v in sorted(R.items()): print(s[:150],'| PDB',p[:150],'|',' '.join('%s:%s'%x for x in sorted(v))[:200])
