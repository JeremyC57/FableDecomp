# mkact2.py: inputs of C_ACTTAB_2: 23 deleting destructors of creature actions become thin rows of the constructor row that names them in slot 0 (uc/act2.tsv, from vtown.py on C_ACTTAB_1's objects)
import os,glob,re,struct,sys
L=os.environ['L']; W=os.environ['W']; RS=os.environ['RS']; os.chdir(W); sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/pk_all']
import census_pairs as CP, pk_all as P
ent=CP.catalog('.'); G='ghidra_out/'; N={k:{t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1]=='?'} for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv'),('Ego_d','egod_carved_names.tsv'))}
VT={}
for l in open('rebuild/manifest/rtti-vtables-full.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    for x in c:
        pass
I=L+'/in/C_ACTTAB_2'; os.makedirs(I+'/src',exist_ok=True); T=[l.rstrip('\n').split('\t') for l in open(L+'/uc/act2.tsv')][1:]
hand=['owner\told\tnew\ttarget']; facts=[]
for a,old,new,by in T:
    par=by.split()[-1]; cls=re.match(r'\?\?_G(\w+)@@',new)[1]; b=bytes(P.rd(int(a,16),80)); n=b.index(b'\xc2\x04\x00')+3
    pd=[k for k in N if new in N[k]]; pe=[k for k in N if new.replace('??_G','??_E') in N[k]]
    nm=' and '.join(x+'.pdb' for x in pd)+(' ('+' and '.join(x+'.pdb' for x in pe)+(' has' if len(pe)==1 else ' have')+' the ??_E form of the same function)' if pe else '')
    s=f"""// {cls}::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of the class table of {cls}
// Leaf: {new}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes, thiscall.
// Name: {nm}. The class table that 0x{par.upper()} stores proves the class.
// The compiler writes this function together with the class table: it is a copy in the object of 0x{par.upper()}, equal to Fable.exe here in bytes and calls.
//   So this row has no code of its own (Option S thin row) and is compiled with that row's flags.
#include "../src/compiled/{ent[par]['Source']}"
"""
    open(f'{I}/src/{a}.cpp','w').write(s); hand.append('\t'.join((a,old,new,a))); facts.append((a,cls,par,n,'+'.join(pd),'+'.join(pe),ent[par].get('CompilerFlags') or '-'))
open(I+'/HAND.tsv','w').write('\n'.join(hand)+'\n'); open(I+'/rows.txt','w').write('\n'.join(x[0] for x in T)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(x[0] for x in T)+'\n')
for f in ('KIT.tsv','nh.tsv'): open(I+'/'+f,'w').write(open(L+'/in/C_STHINGDTOR_3/'+f).read())
open(L+'/uc/act2.facts.tsv','w').write('\n'.join('\t'.join(map(str,x)) for x in facts)+'\n'); [print(*x) for x in facts]
