# mkin_nn3.py: inputs of C_NONAME_3: homes of 9 destructors and 17 deleting destructors under their PDB names (drafts nv/n3/d, headers nv/ovl, thin rows written here)
import os,glob,re,sys,shutil
L=os.environ['L']; os.chdir(os.environ['W']); sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/pk_all']
import census_pairs as CP, pk_all as P
ent=CP.catalog('.'); G='ghidra_out/'; N={k:{t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1]=='?'} for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv'),('Ego_d','egod_carved_names.tsv'))}
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def leaf(a):
    m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(),re.M); return S.get(a) or (m and m[1]) or '?'
OUT={'008278b0','00bcbe80','00820e20','00bcbea0'}; D=L+'/nv/n3/d/'
I=L+'/in/C_NONAME_3'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src'); os.makedirs(I+'/hdr')
hand=['owner\told\tnew\ttarget']; rows=set(); facts=[]
def pdb(n):
    pd=[k for k in N if n in N[k]]; pe=[k for k in N if n.startswith('??_G') and n.replace('??_G','??_E') in N[k]]; return pd,pe
own={'00710900','00811be0','00a87140','0071ee70'}
P2=[l.split() for l in open(L+'/nv/n3/pairs.txt')]+[['00453e84','00454a32','??_GCCombatAbilityBlockLightWeaponAttackDef@@UAEPAXI@Z'],['00453e9e','00454a64','??_GCCombatAbilityBlockHeavyWeaponAttackDef@@UAEPAXI@Z'],['00453eb8','00454a96','??_GCCombatAbilityBlockProjectileWeaponAttackDef@@UAEPAXI@Z']]
for l in P2:
    par=l[0]
    for a,n in zip(l[1::2],l[2::2]):
        if a in OUT or a in own or a in rows: continue
        b=bytes(P.rd(int(a,16),120)); q='??_G' in n; e=b.index(b'\xc2\x04\x00')+3 if q else None
        if not q: e=int({'004d97ce':27,'008fddaa':19,'008fe880':19,'00453e51':25,'009825c0':43}[a])
        m=re.match(r'\?\?(?:_G|1)(\w+)@(?:(\w+)@)?@',n); cls=(m[2]+'::' if m[2] else '')+m[1]; pd,pe=pdb(n); nm=' and '.join(x+'.pdb' for x in pd)+(' ('+' and '.join(x+'.pdb' for x in pe)+(' has' if len(pe)==1 else ' have')+' the ??_E form of the same function)' if pe else '')
        assert pd or pe,(a,n); f=ent[par]['Source']; op=n
        what=f"`scalar deleting destructor'(unsigned int): the deleting destructor in the class table of {cls}" if q else f"~{m[1]}(): the destructor that the compiler writes for {cls}"
        home='' if q else "// Home: pick-any, because the original compiler wrote it (owner, 2026-12-19): both PDBs' type records flag the destructor as compiler-generated; the bytes store no class table\n//   of the class itself; the implicit form matches; the name is the PDB's.\n"
        s=f"""// {cls}::{what}
// Leaf: {n}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {e} bytes, thiscall.
// Name: {nm}. The class table that the constructor stores proves the class.
{home}// The compiler writes this function itself: it is a copy in the object of 0x{par.upper()}, equal to Fable.exe here in bytes and calls.
//   So this row has no code of its own (Option S thin row) and is compiled with that row's flags.
#include "../src/compiled/{f}"
"""
        open(f'{I}/src/{a}.cpp','w').write(s); hand.append('\t'.join((a,leaf(a),n,a))); rows.add(a); facts.append((a,par,e,'+'.join(pd),'+'.join(pe),ent[a].get('CompilerFlags') or '-',ent[par].get('CompilerFlags') or '-',n,leaf(a)))
for f in sorted(glob.glob(D+'*.cpp')):
    a=os.path.basename(f)[:8]
    if a=='00bca770': continue
    shutil.copy(f,I+'/src/'); rows.add(a); n=re.search(r'^// Leaf:\s*(\S+)',open(f,errors='replace').read(),re.M); n=n and n[1]; o=leaf(a)
    if n and o!=n and n[:1]=='?': hand.append('\t'.join((a,o,n,a))); facts.append((a,'own','','+'.join(pdb(n)[0]),'','','',n,o))
for h in sys.argv[1:]: shutil.copy(f'{L}/nv/ovl/rebuild/include/engine/{h}.h',I+'/hdr/')
R=sorted(rows); open(I+'/HAND.tsv','w').write('\n'.join(hand)+'\n'); open(I+'/rows.txt','w').write('\n'.join(R)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
for f in ('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
print(len(R),'rows'); [print(*x) for x in facts]
open(L+'/nv/n3/facts.tsv','w').write('\n'.join('\t'.join(map(str,x)) for x in facts)+'\n')

SIX='00453e51 004d97ce 00710900 008fddaa 008fe880 009825c0'.split()
open(I+'/HOME_CHANGE.tsv','w').write('address\tfrom\tto\trule\n'+''.join(f'{a}\tNODUPLICATES\tANY\tcompiler-generated in the type records of Ego_r.pdb and FableWin.pdb (rule of 2026-12-19, four conditions in the README)\n' for a in SIX))
open(I+'/HAND.tsv','a').write(open(L+'/nv/n3/callees.tsv').read())
