# mkin_nn1.py KIT N: inputs of a C_NONAME kit: the first N rows of nv/nn/ok.rows that stand in no other kit folder's open list, whole sources from nv/nn/d (one line less); C_NONAME_1 also gets the two deleting destructors 00ecca10 00ea5130 as thin rows
import os,sys,shutil,glob
sys.path[:0]=[os.environ['LT']+'/naming_batch']; import census_pairs as CP
L=os.environ['L'];K,N=sys.argv[1],int(sys.argv[2]);os.chdir(os.environ['W']);ent=CP.catalog('.')
skip={l.split('\t')[0] for l in open(L+'/out/noname_count.tsv') if l.rstrip('\n').split('\t')[-1]}
used=set()
for f in glob.glob(L+'/in/C_NONAME_*/rows.txt'):
    if f.split('/')[-2]!=K: used|=set(open(f).read().split())
R=[r for r in open(L+'/nv/nn/ok.rows').read().split() if r not in skip|used][:N]
I=f'{L}/in/{K}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src'); hand=['owner\told\tnew\ttarget']
for r in R: shutil.copy(f'{L}/nv/nn/d/{r}.cpp',I+'/src/')
if K=='C_NONAME_1':
    for a,par,cls,q,vt,old in (('00ecca10','00ecc960','CTalkingTrader2','CV_SickChildScript','0x012F2348','?VecDel@T@@QAEPAXI@Z'),('00ea5130','00ea4ff0','CLostTraderBrother','CV_LostTraderScript','0x012EE034','?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z')):
        new=f'??_G{cls}@{q}@NScript@@UAEPAXI@Z'
        assert '// Leaf: '+old+'\n' in open('rebuild/src/compiled/'+ent[a]['Source'],newline='').read().replace('\r\n','\n')
        open(f'{I}/src/{a}.cpp','w').write(f"""// NScript::{q}::{cls}::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of the class table of the entity {cls}
// Leaf: {new}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 30 bytes, thiscall. Calls 0x00F35B40, ~CEntityScriptBase: the entity's own destructor is empty and expanded here.
// Name: FableWin.pdb (Ego_d.pdb has the ??_E form of the same function). Slot 0 of the class table {vt}, which 0x{par.upper()} ({cls}::Alloc) stores, holds this address.
// The compiler writes this function together with the class table: it is a copy in the object of 0x{par.upper()}, equal to Fable.exe here in bytes and calls.
//   So this row has no code of its own (Option S thin row) and is compiled with that row's flags.
#include "../src/compiled/{ent[par]['Source']}"
"""); hand.append('\t'.join((a,old,new,a))); R.append(a); print(a,ent[a].get('CompilerFlags'),ent[par].get('CompilerFlags'))
R.sort(); open(I+'/HAND.tsv','w').write('\n'.join(hand)+'\n'); open(I+'/rows.txt','w').write('\n'.join(R)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
for f in ('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
print(K,len(R),'rows')
