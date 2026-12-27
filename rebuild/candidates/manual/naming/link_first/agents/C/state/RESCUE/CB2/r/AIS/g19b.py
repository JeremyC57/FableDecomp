# g19b.py : slot-0 homes and the two base destructors of C_AISTATE_1 as thin rows on the Alloc files
import re,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_1/'; G=S+'wt_cb2_g/'
F={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f[len(G+'rebuild/'):] for f in glob.glob(G+'rebuild/src/compiled/00/*/*.cpp')}
SELF={q[0]:q[1] for q in (l.split('\t') for l in open(G+'rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
pdb={}
for n,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'),('Ego_d.pdb','egod_carved_names.tsv')):
    for l in open(G+'ghidra_out/'+f,errors='replace'):
        for x in l.rstrip('\n').split('\t'):
            if x.startswith('??_GCAIS') or x.startswith('??_G?$CAIS') or x.startswith('??1CAIS'): pdb.setdefault(x,set()).add(n)
tab={}; row={}
for l in open(L+'tmp/slotself.out'):
    if l.startswith('OTHER'): q=l.split(); tab[q[4]]=q[1]; row[q[4]]=l.split('| rows')[1].split()[0]
items=[l.rstrip('\n').split('\t')[:3] for l in open(R+'gthin.tsv')]
items+=[('008fdc43','00902532','??1CAIStateGroup_LightHomeCandle@@UAE@XZ'),('008fddaa','00902620','??1CAIStateGroup_TrollBase@@UAE@XZ')]; row['008fdc43']='0090004b'; row['008fddaa']='009003a0'
I=set(open(R+'in.txt').read().split()); H=open(R+'HAND0.tsv').read().rstrip('\n')+'\n'; N=open(R+'new_names.tsv').read().rstrip('\n')+'\n'
for a,p,leaf in items:
    o=subprocess.run(['python3',L+'tools/eqretail.py',R+'cmp/%s.new.obj'%row[a],a,'^'+re.escape(leaf)],capture_output=True,text=True).stdout; sz=int(re.search(r' (\d+) EQ',o)[1])
    al=re.search(r'\?Alloc@(\w+)@@',open(G+'rebuild/'+F[p],errors='replace').read())[1]; sets=', '.join(sorted(pdb.get(leaf,[]),reverse=True))
    c=re.match(r'\?\?(?:_G|1)(?:\?\$)?(\w+)@',leaf)[1]; c2='CAIStateGroup_WorkBase<CAIStateGroupBase>' if '?$' in leaf else c
    unit="// Unit (account C, 2026-12-26): the file of %s::Alloc 0x%s, whose object writes the class table and with it this function (no code of its own).\n"%(al,p.upper())
    if leaf.startswith('??_G'):
        rt=leaf[4:leaf.rindex('@@UAE')] if '?$' not in leaf else '?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@'
        t="// %s::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the destructor, then operator delete when bit 0 of flags is set; returns this\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret 4`; slot 0 of the class table 0x%s (RTTI .?AV%s@@). Name: %s.\n"%(c2,leaf,a.upper(),sz,tab[a].upper(),rt,sets or 'the class name of the RTTI')
    else:
        t="// %s::~%s() -- compiler-generated: the item pointer at +0x14, then the base class\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret`; both PDBs mark it compiler-generated. Name: %s.\n// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, CAIStateGroupBase::~CAIStateGroupBase 0x008FD288 (tail jump).\n"%(c,c,leaf,a.upper(),sz,sets)
        unit=unit.replace('writes the class table and with it this function','writes this function')
    if not sets: print('NO PDB',a,leaf)
    if 'jmp' in o: pass
    open(R+'e/%s.cpp'%a,'w').write(t+unit+'#include "../%s"\n'%F[p])
    if a not in I: I.add(a); H+='\t'.join((a,SELF.get(a,'?'),leaf,a))+'\n'; N+='%s\t%s\n'%(a,leaf)
    if a not in SELF: print('NO SELF',a)
    print(a,sz,sets,al)
open(R+'in.txt','w').write('\n'.join(sorted(I))+'\n'); open(R+'all.txt','w').write('\n'.join(sorted(I))+'\n'); open(R+'HAND0.tsv','w').write(H); open(R+'new_names.tsv','w').write(N); print(len(I))
