# mkin_d1.py: inputs of C_DEL1_1
import os,re,sys,shutil,glob
L=os.environ['L'];os.chdir(os.environ['W']);sys.path[:0]=[os.environ['LT']+'/naming_batch',L+'/tools',os.environ['LT']+'/coordinator'];import census_pairs as CP
import decl_check as DC
ent=CP.catalog('.');I=f'{L}/in/C_DEL1_1';shutil.rmtree(I,ignore_errors=True);os.makedirs(I+'/src');os.makedirs(I+'/hdr/engine');D=L+'/nv/del1/d/'
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}; leaf=lambda t:(re.findall(r'^// Leaf:\s*(\S+)',t,re.M) or [''])[0]
P={'0044c3aa':'0044fa51 0044fa6d','0045647d':'0045ce06 0045ce22 0045645d','004564b5':'0045d2d1','004de8c2':'004e0d62 004e0d7e','004e06c3':'004e26d5 004e26f1','004e0860':'004e27c4 004e27e0','007156b0':'00719c50 00719c70','0072f0f0':'00730420 00730440','0073fea0':'0073ff40','007b2db0':'007b5110 007b5130','007b7bc0':'007b8090 007b80b0 007b7e70','007eebe0':'007eef60','0084aee0':'00812130','008ec850':'008ece80','009041a0':'0084b670 0084b690','009380e0':'00938180','009381b0':'00938250'}
C={'004564b5':'CRegionDef','0044c3aa':'CTattooDef','0045647d':'CEntitySoundDef','004de8c2':'CBossDef','004e06c3':'CShopDef','004e0860':'CExperienceDef','006b0730':'CTCPhysicsBase','007156b0':'CTCScriptedControl','0072f0f0':'CTCDummyVillager','0073fea0':'NCreatureMode::CModeSitChair','007b2db0':'CTCGuard','007b7bc0':'CTCOverheadDisplay','007eebe0':'CTCSmashableBase','0084aee0':'NEntityEvents::CEventShownItem','008ec850':'CTCDegradableBase','009041a0':'NEntityEvents::CEventExpressionPerformedTo','009380e0':'NCreatureMode::CModeSitChairBored','009381b0':'NCreatureMode::CModeSitChairSleeping'}
def names(r):
    sc,sy=DC.read(f'{L}/nv/ovlo/{r}.obj'); return sorted({str(k[2]) for k in map(DC._key(sc).get,DC._key(sc))})
H=[];R=[];HC=[];LB=[];MR=[];CE=[]
def src(a): return open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read()
def old(a):
    return S.get(a) or leaf(src(a))
for p,ts in P.items():
    if os.path.exists(D+p+'.cpp') and open(D+p+'.cpp').read()!=src(p): shutil.copy(D+p+'.cpp',I+'/src/');R.append(p)
    q=C[p].split('::');m='@'.join(reversed(q));sp='../src/compiled/'+ent[p]['Source']
    dt=[t for t in ts.split() if t not in('0045645d','004df92a','004dd3c4','004dbaaf','007b7e70')]
    for a in ts.split():
        U=f"// Unit: Option S thin row (owner ruling 2026-11-24) of 0x{p.upper()}, the constructor, whose file writes the class table and with it this function; it has no code of its own.\n"
        E=f"// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}; the callees are named by the unit.\n#include \"{sp}\"\n"
        if a==dt[0]:
            n=f'??_G{m}@@UAEPAXI@Z'; t=f"// {C[p]}::`scalar deleting destructor'(unsigned int) -- the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set\n// Leaf: {n}\n"+U+E
        elif a in dt:
            n=f'??1{m}@@UAE@XZ'; t=f"// {C[p]}::~{q[-1]}() -- the destructor the compiler makes: the members with a destructor in reverse order, then the base class\n// Leaf: {n}\n"+U+f"// Name: flagged as compiler-generated in Ego_r.pdb and FableWin.pdb; the deleting destructor of the class (slot 0 of its table) calls it.\n"+E
        else:
            pre,what={'0045645d':('??1CSoundMap@@','CSoundMap::~CSoundMap() -- the destructor the compiler makes for the member of CEntitySoundDef'),'004df92a':('??0?$map@','std::map<EOpinionAttitudeType, float>::map() -- STLport default constructor'),'004dd3c4':('??0?$_Rb_tree@','std::_Rb_tree<EOpinionAttitudeType, ...>::_Rb_tree(compare, allocator) -- STLport constructor'),'004dbaaf':('??0?$_Rb_tree_base@','std::_Rb_tree_base<...>::_Rb_tree_base(allocator) -- STLport: allocates the header node'),'007b7e70':('??1?$_List_base@U?$pair@JM','std::_List_base<std::pair<long, float> >::~_List_base() -- STLport: frees all nodes, then the head node')}[a]
            c=[x for x in NM(p) if x.startswith(pre)] if 0 else None
            sys.path; n=open(f'{L}/nv/del1/nm_{a}.txt').read().strip()
            t=f"// {what}\n// Leaf: {n}\n"+U.replace(', the constructor, whose file writes the class table and with it this function',', whose file uses this function, so its object holds it')+E
        R.append(a); open(f'{I}/src/{a}.cpp','w').write(t); o=old(a); o!=n and H.append((a,o,n,a))
        if n.startswith('??1') and (a in dt or a=='0045645d'): HC.append(a)
for a in ('004e0701','004e088a','007b4420','008116d0'):
    shutil.copy(D+a+'.cpp',I+'/src/'); R.append(a); n=leaf(open(D+a+'.cpp').read()); o=old(a); o!=n and H.append((a,o,n,a))
if os.path.exists(L+'/nv/del1/hand_extra.tsv'): H+=[tuple(l.rstrip('\n').split('\t')) for l in open(L+'/nv/del1/hand_extra.tsv') if l.strip()]
R=sorted(set(R));open(I+'/rows.txt','w').write('\n'.join(R)+'\n');open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
open(I+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in sorted(set(H),key=lambda h:(h[0],h[0]!=h[3]))))
open(I+'/HOME_CHANGE.tsv','w').write('address\tfrom\tto\trule\n'+''.join(a+'\tNODUPLICATES\tANY\tcompiler-generated in Ego_r.pdb and FableWin.pdb (tpi_flags.py), implicit form, no store of a class table of its own (EXTRA_RULES 2026-12-19)\n' for a in sorted(HC)))
CEs={'0044fa6d':'CTattooDef','0045ce22':'CEntitySoundDef','004e26f1':'CShopDef','004e27e0':'CExperienceDef','007b5130':'CTCGuard','0084b690':'NEntityEvents::CEventExpressionPerformedTo'}
open(I+'/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join(f"{a}\tModule\t{ent[a].get('Module')}\t{m}\n" for a,m in sorted(CEs.items())))
for f in('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
for h in ('CShopDef','CTCSmashableBase','CTCDegradableBase','CAnimFilterOf2Groups'): shutil.copy(f'{L}/nv/ove/rebuild/include/engine/{h}.h',I+'/hdr/engine/')
print(len(R),'rows',len(H),'HAND')
for a in R:
    if a in {h[0] for h in H if h[0]==h[3]}: print(a,ent[a].get('Module'),'|',ent[a].get('Function'),'|',ent[a].get('CompilerFlags'))
