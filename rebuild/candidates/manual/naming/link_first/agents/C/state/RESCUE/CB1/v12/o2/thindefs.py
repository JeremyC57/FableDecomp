# thin rows of the definition factories (option S)
import glob,os,re,subprocess
H=os.environ['H']
F={'CBossDef':('004e0d4c','0124185C',{'C':'004de8c2','D':'004e0d7e','G':'004e0d62'}),
'CShopDef':('004e26bc','01241F9C',{'C':'004e06c3','D':'004e26f1','G':'004e26d5'}),
'CMultiStaticMeshDef':('004e31fa','0124265C',{'C':'004e1516','G':'004e3210'}),
'CSoundAtmospheresDef':('004e32e3','012427A4',{'C':'004e1748','G':'004e32f9'}),
'CVillageDef':('004e213b','01241DDC',{'C':'004dff04','D':'004e2170','G':'004e2154'}),
'CHeroMorphDef':('004e4219','01242BCC',{'C':'004e373b','D':'004e424b','G':'004e422f'}),
'CObjectAugmentationsDef':('004ec526','01243974',{'C':'004ebba3','D':'004ecafd','G':'004ecae1'}),
'CCarriedReadableDef':('004d92b0','0123DB94',{'C':'004d5eca','G':'004d92c6'}),
'CFireheartMinigameDef':('004d982f','0123E584',{'C':'004d6638','D':'004d9861','G':'004d9845'}),
'CInterestingToVillagersDef':('004d4fcf','0123C6D4',{'G':'004d89ca'}),
'CTCVolumeContainmentTrackerDef':('004d94c8','0123E0C4',{'C':'004d6320'})}
N={'C':('??0%s@@QAE@XZ','%s::%s()','the constructor that the compiler makes'),'D':('??1%s@@UAE@XZ','%s::~%s()','the destructor that the compiler makes'),'G':('??_G%s@@UAEPAXI@Z',"%s::`scalar deleting destructor'(unsigned int)",'slot 0 of the class table')}
def path(a): return os.path.basename(glob.glob(f'{H}/src/compiled/*/*/*_{a}.cpp')[0])
def inc(a): return f'#include "../src/compiled/{a[:2]}/{a[2:4]}/{path(a)}"\n'
allr=[]
for c,(f,vt,r) in F.items():
    if f not in ('004d94c8','004d4fcf'): allr.append(f)
    for k,a in r.items():
        s,n,d=N[k]; n=n%((c,c) if n.count('%s')==2 else c)
        open(f'src/{a}.cpp','w').write(f'''// {n} -- {d}
// Leaf: {s%c}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}. Class table: 0x{vt} (RTTI .?AV{c}@@).
// Thin row of 0x{f.upper()} {c+'::'+c+'()' if f=='004d4fcf' else c+'::Alloc'}: the class declares no such member (both PDBs mark it as the compiler's), and that file makes VC7.1 write it.
'''+inc(f)); allr.append(a)
M={'004df92a':('004e26bc','CShopDef','EOpinionAttitudeType, float'),'004ebab0':('004ec526','CObjectAugmentationsDef','EObjectAugmentationType, CObjectAugmentationParticleSet'),'004df8ad':('004ec526','CObjectAugmentationsDef','EObjectAugmentationType, CDefString')}
L={'004df92a':'??0?$map@W4EOpinionAttitudeType@@MU?$less@W4EOpinionAttitudeType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAE@XZ',
'004ebab0':'??0?$map@W4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@4@@std@@QAE@XZ',
'004df8ad':'??0?$map@W4EObjectAugmentationType@@VCDefString@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@4@@std@@QAE@XZ'}
for a,(f,c,t) in M.items():
    open(f'src/{a}.cpp','w').write(f'''// std::map<{t}>::map() -- the constructor of an empty map (STLport 4.6 _map.h)
// Leaf: {L[a]}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, compiled for size.
// Thin row of 0x{f.upper()} {c}::Alloc: the constructor of {c} calls it, and the file holds the copy.
'''+inc(f)); allr.append(a)
allr.append('004d89b4')
P1='U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@'; P2='U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@'; P3='U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@'
def tr(k,E,P): return '??%s?$_Rb_tree@W4%s@@%sU?$_Select1st@%s@3@U?$less@W4%s@@@3@V?$allocator@%s@3@@std@@QAE@%s'%(k,E,P,P,E,P,'XZ' if k=='1' else 'ABU?$less@W4%s@@@1@ABV?$allocator@%s@1@@Z'%(E,P))
for a,f,c,t,k,E,P,w in (('004dd2d7','004ec526','CObjectAugmentationsDef','EObjectAugmentationType, CObjectAugmentationParticleSet','0','EObjectAugmentationType',P1,'0x004EBAB0'),
  ('004dd301','004ec526','CObjectAugmentationsDef','EObjectAugmentationType, CDefString','0','EObjectAugmentationType',P2,'0x004DF8AD'),
  ('004dd3c4','004e26bc','CShopDef','EOpinionAttitudeType, float','0','EOpinionAttitudeType',P3,'0x004DF92A'),
  ('004eb98f','004ec526','CObjectAugmentationsDef','EObjectAugmentationType, CObjectAugmentationParticleSet','1','EObjectAugmentationType',P1,'0x004ECAFD')):
    open(f'src/{a}.cpp','w').write(f'''// std::_Rb_tree::{'_Rb_tree(const less&, const allocator&)' if k=='0' else '~_Rb_tree()'} of map<{t}> -- {'an empty tree: only the header node' if k=='0' else 'clears the tree and frees the header node'} (STLport 4.6 _tree.h)
// Leaf: {tr(k,E,P)}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, compiled for size; {'its one call is in the constructor of the map' if k=='0' else 'called in ~CObjectAugmentationsDef'} {w}.
// Thin row of 0x{f.upper()} {c}::Alloc: the file holds the copy.
'''+inc(f)); allr.append(a)
open('defs.lst','w').write('\n'.join(allr)+'\n'); print(len(allr))
