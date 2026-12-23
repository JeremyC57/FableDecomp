"""canon.py : for every other-name copy (NAMES) the right name of each differing relocation, and which side takes the edit. -> tmp/canon.tsv
rule: 1 the landed row at the retail address; 2 the one side whose exact name stands in a PDB name set; 3 else open."""
import sys,os,collections,re;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
PDB=collections.defaultdict(set)
for f,c in(('egor_pdb_names.tsv',1),('fablewin_pdb_names.tsv',1),('egod_carved_names.tsv',0)):
    for l in open(ROOT+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c: PDB[q[c]].add(f.split('_')[0])
if __name__=='__main__':
    g=open(sys.argv[2] if len(sys.argv)>2 else ME+'/tmp/canon.tsv','w'); g.write('function\thome\tholder\tretail\thome_name\tcopy_name\tright\tbasis\tedit_side\n'); K=collections.Counter(); seen=set()
    for l in open(sys.argv[1] if len(sys.argv)>1 else ME+'/tmp/names.tsv').read().splitlines()[1:]:
        q=l.split('\t'); n,h,a,_,hn,cn,va,L=q[:8]
        if (n,a,hn,cn,va) in seen: continue
        seen.add((n,a,hn,cn,va))
        if not L and va in CAT:
            m=re.search(r'^//\s*Leaf:\s*(\S+)',source(va),re.M); L=m[1] if m else ''
        lit=lambda s:s.startswith(('??_C@','__real@'))
        std=lambda s:not re.search(r'_0[01][0-9a-fA-F]{6}|SVector|CEmitterArray|CPrimitiveHandleList|CAttachedPrimitiveList',s)
        if L and L not in(hn,cn) and L not in PDB: r,b='?','the landed row itself has a third spelling '+L
        elif L and not std(L): r,b='?','the landed row itself has a stand-in name '+L
        elif L and not lit(hn) and not lit(cn): r,b=L,'landed row'+(' +PDB '+','.join(sorted(PDB[L])) if L in PDB else '')
        elif (hn in PDB)!=(cn in PDB): r=hn if hn in PDB else cn; b='PDB '+','.join(sorted(PDB[r]))
        else: r,b='?','both in a PDB' if hn in PDB else 'neither in a PDB'
        if r=='?' and not b.startswith('the landed') and not lit(hn) and not re.search(r'_00[0-9a-fA-F]{6}|_01[0-9a-fA-F]{6}|N_00',hn): r,b=hn,'home spelling (no landed name at the address, no PDB decides)'
        s='?' if r=='?' else ' '.join((['home'] if hn!=r else [])+(['copy'] if cn!=r else []))
        K[(b.split(' +')[0].split(' ')[0],s)]+=1; g.write('\t'.join([n,h,a,va,hn,cn,r,b,s])+'\n')
    print(K)
