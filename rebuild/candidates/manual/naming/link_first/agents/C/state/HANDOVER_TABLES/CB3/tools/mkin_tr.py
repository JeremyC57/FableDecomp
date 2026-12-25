# mkin_tr.py: inputs of C_TREEFILER_1 (drafts nv/tr/d, headers nv/ovl, two thin deleting destructors)
import os,re,shutil,glob,sys
L=os.environ['L'];os.chdir(os.environ['W']);sys.path[:0]=[os.environ['LT']+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.');I=L+'/in/C_TREEFILER_1';shutil.rmtree(I,ignore_errors=True);os.makedirs(I+'/src');os.makedirs(I+'/hdr')
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def leaf(a):
    m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(),re.M); return S.get(a) or (m and m[1]) or '?'
hand=['owner\told\tnew\ttarget'];rows=[]
for f in sorted(glob.glob(L+'/nv/tr/d/*.cpp')):
    a=os.path.basename(f)[:8]; shutil.copy(f,I+'/src/'); n=re.search(r'^// Leaf:\s*(\S+)',open(f).read(),re.M)[1]; hand.append('\t'.join((a,leaf(a),n,a))); rows.append(a)
for a,par,c,pd in (('00bcbe80','00bca770','CEnginePrimitiveManagerSpriteTrails','Ego_r.pdb (FableWin.pdb has the ??_E form of the same function)'),('00bcd7a0','00bcc5f0','CEnginePrimitiveManagerWeaponTrails','FableWin.pdb (Ego_d.pdb has the ??_E form of the same function)')):
    open(f'{I}/src/{a}.cpp','w').write(f"""// {c}::`scalar deleting destructor'(unsigned int): the deleting destructor in the class table of {c}
// Leaf: ??_G{c}@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 30 bytes, thiscall.
// Name: {pd}. The class table that the constructor 0x{par.upper()} stores proves the class.
// The compiler writes this function itself: it is a copy in the object of 0x{par.upper()}, equal to Fable.exe here in bytes and calls.
//   So this row has no code of its own (Option S thin row) and is compiled with that row's flags.
#include "../src/compiled/{ent[par]['Source']}"
"""); hand.append('\t'.join((a,leaf(a),f'??_G{c}@@UAEPAXI@Z',a))); rows.append(a)
for h in ('CEngineTreeFiler','CEngineVertexBufferPool','CEnginePrimitiveManagerSpriteTrails','CEnginePrimitiveManagerWeaponTrails'): shutil.copy(f'{L}/nv/ovl/rebuild/include/engine/{h}.h',I+'/hdr/')
R=sorted(rows); open(I+'/HAND.tsv','w').write('\n'.join(hand)+'\n'); open(I+'/rows.txt','w').write('\n'.join(R)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
for f in ('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
open(I+'/HOME_CHANGE.tsv','w').write('address\tfrom\tto\trule\n'+''.join(f'{a}\tNODUPLICATES\tANY\tcompiler-generated in the type records of Ego_r.pdb and FableWin.pdb (rule of 2026-12-19, four conditions in the README)\n' for a in ('00bcbea0','00bcd7c0')))
c=L+'/nv/tr/callees.tsv'
if os.path.exists(c): open(I+'/HAND.tsv','a').write(open(c).read())
