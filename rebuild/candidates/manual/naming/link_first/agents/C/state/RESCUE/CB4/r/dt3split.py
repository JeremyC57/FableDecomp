"""dt3split.py (after dt3make.py): in/C_DEFTAB_3F keeps the combat abilities and the classes of the first trials; the classes below go to in/C_DEFTAB_3G"""
import re,os,glob,shutil,collections
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'; F=L+'C_DEFTAB_3F/'; G=L+'C_DEFTAB_3G/'
CL='CSmashableDef CActionUseDef CAppearanceModifierDef CEntitySoundDef CAppearanceDef CAnimatingObjectDef CTavernGameDef CExperienceDef CHeroSuitDef CQuestCardDef CHeroExperienceDef CWeaponDef CThingBuildingDef CEnvironmentThemeDef CAppearanceModifierScalingDef CEngineLocalDetailLayerDef CAbilityTrackDef CAbilityButtonGuiDef CObjectAugmentationParticleSet CAnimationSet'.split()
for k in('src','hdr','tests'): shutil.rmtree(G+k,ignore_errors=True)
os.makedirs(G+'src'); os.makedirs(G+'hdr'); mv=[]
def cls(f):
    s=re.search(r'// Leaf: (\S+)',open(f).read())[1]; m=re.search(r'(?:\?\?_?[0-9A-Z]|\?\w+@)(\w+)@@',s) ; return 'CAnimationSet' if '$Transfer@VCAnimationSet' in s else m[1]
C=collections.defaultdict(list)
for f in sorted(glob.glob(F+'src/*.cpp')):
    a=os.path.basename(f)[:8]; c=cls(f); C[c].append(a)
    if c in CL: shutil.move(f,G+'src/'); mv.append(a)
R=open(F+'rows.txt').read().split(); N=open(F+'names.txt').read().split('\n')
for D,keep in((F,lambda a:a not in mv),(G,lambda a:a in mv)):
    open(D+'rows.txt','w').write(''.join(a+'\n' for a in R if keep(a))); open(D+'names.txt','w').write(''.join(l+'\n' for l in N if l and keep(l[:8]))); open(D+'desc.py','w').write('D={}\n')
S={D:''.join(open(x).read() for x in glob.glob(D+'src/*.cpp')) for D in(F,G)}
for h in sorted(glob.glob(F+'hdr/*.h')):
    b=os.path.basename(h); o='rebuild/include/engine/'+b; sw=set(re.findall(r'FABLE_RETAIL_\w+',open(h).read()))-(set(re.findall(r'FABLE_RETAIL_\w+',open(o).read())) if os.path.exists(o) else set())
    use=[D for D in(F,G) if any(re.search(r'#define '+x+r'\b',S[D]) for x in sw)]
    print(b,[d[-3:-1] for d in use]); assert len(use)==1,(b,use)
    if use==[G]: shutil.move(h,G+'hdr/')
for D in(F,G): open(D+'NEW','w').write(''.join('rebuild/include/engine/'+x+'\n' for x in sorted(os.listdir(D+'hdr'))))
for f in glob.glob(F+'tests/*/*/*_test.cpp'):
    if f[-17:-9] in mv: o=G+f[len(F):]; os.makedirs(os.path.dirname(o),exist_ok=True); shutil.move(f,o)
print({c:v for c,v in C.items() if c in CL}); print('F',len(open(F+'rows.txt').read().split()),'G',len(mv)); print({c:v for c,v in C.items() if c not in CL})
