# trial texts of the ten C_USED_4 rows on the shared persist headers; usage tr.py [variant] [addr...]
import os,sys,subprocess; A=sys.argv[1:]; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs
W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_USED4/'
SS={}
for f,a_,b_ in(('self_symbols.tsv',1,0),('reloc_bindings.tsv',0,1)):
    for l in open(W+'rebuild/oracles/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t'); len(q)>1 and SS.setdefault(q[a_],q[b_])
for l in subprocess.run(['grep','-rHoP',r'^// Leaf: \K\S+','--include=*.cpp',W+'rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    p=l.rsplit('.cpp:',1)
    if len(p)==2: SS[p[1]]=p[0][-8:]
BASE='CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE CDATAINPUTSTREAM CDATAOUTPUTSTREAM CMEMORYDATAINPUTSTREAM CPERSISTCONTEXT CPERSISTCONTEXT_TRANSFER_BINARY_BODY'.split()
VAR={'A':'CPERSISTTRAITS_BOOL_CLASS CPERSISTTRAITS_FLOAT_CLASS'.split(),'E':'CPERSISTTRAITS CPERSISTTRAITS_BINARYIN_BODY PASS22_CPSCLIGHT_DATABASE_SERIALISE CPERSISTCONTEXT_TRANSFER_SIZE'.split(),'D':'CPERSISTTRAITS_BOOL_CLASS CPERSISTTRAITS_FLOAT_CLASS CPERSISTCONTEXT_TRANSFER_SIZE'.split(),'B':'CPERSISTTRAITS PASS22_CPSCLIGHT_DATABASE_SERIALISE'.split(),
 'F':'CPERSISTTRAITS PASS22_CPSCLIGHT_DATABASE_SERIALISE CPERSISTCONTEXT_TRANSFER_SIZE'.split(),'C':'CPERSISTTRAITS CPERSISTTRAITS_BINARYIN_BODY PASS22_CPSCLIGHT_DATABASE_SERIALISE'.split()}
INC='#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CMemoryDataInputStream.h"\n#include "engine/CDataOutputStream.h"\n'
R={
'006773f0':('CActionUseDef','Transfer','TUTORIAL_CATEGORIES_PASS26 CACTIONUSEDEF_TUTORIAL_CATEGORY_PASS33 CACTIONUSEDEF_VIRTUAL_MODEL CACTIONUSEDEF_MEMBER_TYPES','AnimationGroup SnapToActionPoint IgnoreActionPoints TutorialCategory'),
'006bc290':('CRegion','TransferGameState','CREGION CREGION_TRANSFERGAMESTATE','AppearOnWorldMap CreatureGenerationEnabled SoundThemesEnabled'),
'0074c5f0':('CCreatureGeneratorDef','Transfer','CCREATUREGENERATORDEF_VIRTUAL_DECLS','V:RandomEffects RandomSoundCriteria SecondsBetweenEffects SecondsBetweenSoundEffects'),
'0077ce00':('CHighlightItemDef','Transfer','CHIGHLIGHTITEMDEF CHIGHLIGHTITEMDEF_RTTI_DECLS','StartAsRunning ParticleEmitter PickupParticleEmitter RotationSpeed DistanceFromGround BobTime BobDistance StartAsRunningDelay'),
'007b1f10':('CFishingDef','Transfer','CFISHINGDEF_PASS22 CFISHINGDEF_VIRTUAL_DECLS','V:FishTypes FishingSpotProximity FishingSpotMinDepth FishingSpotMinHeightDiff FishingSpotMaxHeightDiff PointsPerFishingLevel SlowFishingSpeed NormalFishingSpeed FastFishingSpeed FastestFishingSpeed FishWeightRainMult FishWeightSnowMult FishWeightMistMult BaseWaitPeriodSeconds MaxRandomWaitPeriodSeconds HookWindowSeconds BaseHookPresses MaxRandomHookPresses StrainIncreasePerPress'),
'007b5740':('CActivateQuestDef','Transfer','CACTIVATEQUESTDEF CACTIVATEQUESTDEF_RTTI_DECLS','ScriptName LoadResources'),
'007b7d20':('COverheadDisplayDef','Transfer','COVERHEADDISPLAYDEF_VIRTUAL_MODEL','DisplayDamage DisplayRepair DisplayRenown'),
'007d0070':('CShoveHaPennyRegionDef','Transfer','','Start Score'),
'007d0a40':('CTavernGameShoveHaPennyDef','Transfer','CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS',None),
'007e81b0':('CReadableDef','Transfer','CREADABLEDEF_DEF_VIRTUALS CREADABLEDEF_USEINFO_PASS24','UseInfoDisplay')}
def head(a):
    import glob; return open(glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0],errors='replace').read()
def text(a,v):
    c,f,d,m=R[a]; x=''.join('#define FABLE_RETAIL_%s\n'%s for s in BASE+VAR[v]+d.split())
    if a in('006773f0','007b5740','0074c5f0'): x+='#define FABLE_RETAIL_CDEFSTRING_TRANSFER\n#define FABLE_RETAIL_CCREATUREDEF_TRANSFER\n'
    if a=='006773f0': x+='#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE_ETUTORIALCATEGORY\n'
    b=('\n'.join('    context.%s(%s);'%(('TransferVector',s[2:]) if s[:2]=='V:' else ('Transfer',s)) for s in m.split(' ')) if m else head(a).rsplit('::Transfer(CPersistContext& context)\n{\n',1)[1].rsplit('}',1)[0].replace('Transfer("", ','Transfer('))
    return x+INC+'#include "engine/%s.h"\n#include "engine/CPersistContext.h"\n\nvoid %s::%s(CPersistContext& context)\n{\n%s\n}\n'%(c,c,f,b.rstrip())
def go(a,v,x=None,tag=''):
    t='%s_%s%s'%(a,v,tag); c=K+'o/%s.cpp'%t; o=K+'o/%s.obj'%t; open(c,'w').write(x or text(a,v)); os.path.exists(o) and os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'hdr'),capture_output=True,text=True)
    if not os.path.exists(o): print(a,v,'NO OBJECT',(r.stdout+r.stderr)[-700:]); return
    F=funcs(o); k=[k for k in F if k.startswith('?%s@%s@@'%(R[a][1],R[a][0]))]
    print(a,v,[(len(F[z][1]),str(Z7.eq(F[z][1],F[z][2],int(a,16)) or 'EQ')[:120]) for z in k],'of',len(F))
    for z in F:
        if z not in k: print('     ',len(F[z][1]),F[z][0],(Z7.eq(F[z][1],F[z][2],int(SS[z],16)) or 'same as '+SS[z]) if z in SS else 'no self home',z[:120])
if __name__=='__main__':
    v=A[0] if A else 'A'
    for a in A[1:] or R: go(a,v)
