"""pdbset.py: which PDB name sets hold the new names of a kit (README text). sentence(HN), HN = HAND0 lines [row, old, new, row]"""
import sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tt/act2/vt/ghidra_out/'; D={}
for n,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'),('Ego_d.pdb','egod_carved_names.tsv')):
    for l in open(L+f,errors='replace'):
        for x in l.rstrip('\n').split('\t')[1:]:
            if x[:1]=='?': D.setdefault(x,set()).add(n)
u=lambda a:'0x'+a.upper(); j=lambda r:' '.join(map(u,sorted(r)))
def sentence(HN):
    no=[q[0] for q in HN if q[2] not in D]; one={}
    for q in HN:
        if len(D.get(q[2],()))==1: one.setdefault(next(iter(D[q[2]])),[]).append(q[0])
    bad=[q for q in HN if q[2] not in D and not q[2].startswith('??_G')]
    if bad: print('NAMES IN NO PDB, not ??_G:',bad)
    s='All new names are in the PDBs' if not no else '%d of the new names are in the PDBs'%(len(HN)-len(no))
    if one: s+=', these in one of the three only: '+'; '.join('%s in %s'%(j(r),n) for n,r in sorted(one.items()))
    s+='.'
    if no: s+=' The PDBs have no line for the deleting destructors %s: there the class is the one of the RTTI that the table in Fable.exe names, and `??_G...@@UAEPAXI@Z` is what the compiler writes for it.'%j(no)
    return s
def slot0(K):
    r=[l.split('\t') for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/gthin.tsv'%K) if l.strip()]; I=set(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/in.txt'%K).read().split())
    r=[q for q in r if q[0] in I]
    return '''**Deleting destructors.** %d homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: %s. The gate does not ask a HOME_CHANGE line for a deleting destructor.

'''%(len(r),j(q[0] for q in r))
