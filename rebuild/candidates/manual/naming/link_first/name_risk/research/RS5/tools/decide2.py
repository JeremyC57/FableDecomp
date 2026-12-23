"""decide2.py: the SHARED rows that no shape rule settles: written decisions, each compiled where the edit can be written"""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
import treewrite
from sharedprove import *
import cppname as P
DEC={}
def K(a,ev): DEC[a]=('keep',None,selfn[a],ev)
def Fn(al,stem,ev):
    for a in al.split(): DEC[a]=('fn',stem,None,ev)
def Tk(a,rep,new,ev): DEC[a]=('tok',rep,new,ev)
def X(a,text,new,ev): DEC[a]=('text',text,new,ev)
GEN='no name set, table or caller names it: generated:link-only'
# --- FableWin converting constructors, placed by their neighbours
for a,u in dict([('0093e870','Torch'),('0093edb0','Patrol'),('0093fa90','SecuritySweep'),('009405a0','PickCrops'),('009407e0','Horn'),('00943aa0','CarryCrate')]).items():
    u='CVillageTask'+u; n='??$?0V%s@@@?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@AAV?$CIntelligentPointer@V%s@@@@@Z'%(u,u)
    assert pdb.get(n),n
    DEC[a]=('conv',u,n,'FableWin (one PDB set) has exactly 7 instances of this constructor for CVillageTaskBase, retail 7 functions; this one lies between functions of %s and its state group'%u)
K('0065e37e','the called copy; the FableWin instance for the class itself (??$?0VCVillageTaskBase@@@..AAV0@@Z) or the copy constructor: same code, one address')
K('004a9730','the called copy (18 callers)'); K('0050f410','the called copy (4 callers)')
# --- GetPointType
for a,c,q in (('005ecfd0','CTCCameraPointScripted',0),('0087b7e0','CTCCameraPointFixedDolly',1),('0087b9f0','CTCCameraPointTrack',1)):
    n='??$GetPointType@V%s@@@CTCCameraPointDefinitionBase@@%s_NPAP%sV%s@@@Z'%(c,'QBE' if q else 'QAE','B' if q else 'A',c); assert pdb.get(n),n
    rep=[('CTCCameraPointFixedPoint',c)]
    if q: rep+=[(r'GetPointType\(T\*\* out\)','GetPointType(const T** out) const'),(r'static_cast<T\*>\(this\)','static_cast<const T*>(this)'),(r'GetPointType<(\w+)>\(\1\*\*\);',r'GetPointType<\1>(const \1**) const;')]
    Tk(a,rep,n,'compares GetCameraPointType() with the value that the class\'s own virtual returns (RTTI table slot 28); PDB instance')
K('00850780','type value 0 = CTCCameraPointFixedPoint::GetCameraPointType; PDB')
Fn('00737160','GetIfTypeOne','asks slot 3 (+0xc), not the camera points\' slot 28: another class, no caller; '+GEN+':template=CTCCameraPointDefinitionBase::GetPointType')
# --- typed by table and PDB
Tk('008fcf30',[(r'\bT\b','CAIStateGroupBase'),(r'\bRun\b','Process')],'?Process@CAIStateGroupBase@@QAEXXZ','its caller CAIBrain::SuspendableProcess 0088b7a0 uses this name')
for a,c in (('00b9e570','CEngineInternalPrimitiveMorphedStaticMesh'),('00bd2b70','CEngineInternalPrimitiveMorphedAnimatedMesh'),('00bd2d50','CEngineInternalPrimitive2DMorphedAnimatedMesh')):
    n='?Update@%s@@UAEXABVCEnginePrimitive@@K@Z'%c; assert pdb.get(n)
    DEC[a]=('hand',None,n,'slot 5 of that class\'s RTTI table; Ego_r and FableWin')
DEC['00c26670']=('hand',None,'?GetPositionFlag@CPooledResource@@UAE_NPAUCSoundEventManager@@@Z','slot 8 of CPooledResource\'s table 012b3fdc; two rows use this name')
Fn('00c37980','GetByteMember','slot 8 of table 012b5370; '+GEN)
Tk('00982db0',[('CThingFilter_HasBuildingAsHome','CThingFilter_IsCreatureType'),(r'const CThingAICreature& creature','const CThingCreatureBase& creature')],'??RCThingFilter_IsCreatureType@@QBE_NABVCThingCreatureBase@@@Z','FableWin (one PDB set): compares GetCreatureType 0x00662000 with its member; it stands before the functions of CAIStateGroup_OpinionReactionRoot')
K('006a7f70','reads GetHomeBuilding: the PDB name fits')
Fn('009e23f0','GFXScaleByHeight','reads the height of the render target'); Fn('009e23a0','GFXScaleByWidth','x')
Fn('00c258d0','NormaliseReturnLength','libpk\'s own vector (one caller 00c1d4e0, libpk); the PDB name is at 00a14480 with 16 callers; '+GEN); K('00a14480','16 game callers, PDB')
Fn('007bed10','HasFrameLimitPassed','true when GetFrame() is above the member at +0x60; '+GEN)
Fn('00953890','DestroyActionAndBuffer','frees the member at +0x120 and runs ~CCombatActionBase: a destructor of an unknown action class; '+GEN)
Fn('00c52a80','ReadTimeStamp','reads the time stamp counter, no caller; '+GEN)
K('0065de8a','15 callers, PDB; the other row (B) is the list of const CThing pointers')
Fn('0076d850','find','calls the landed std::__find over the list<CIntelligentPointer<const CThing>> iterator; '+GEN+':template=std::find')
Fn('0052e0a0 00535320','find','std::find over a tree iterator, tag dispatch to the landed __find; '+GEN+':template=std::find')
Fn('005ba222','Increment','the spelling of the 31 landed instances; '+GEN+':template=_Rb_tree_iterator::operator++')
Fn('005e0f40 00518b60 004b8330 00755c60 004b82d0 006f0560 0086aaf0 00a3fb90','ConstructPairCopy','FAMILY_STEMS2 (reviewed stem); '+GEN)
Fn('00403510 004404b0','DestroyElementMembers','FAMILY_STEMS2 (reviewed stem); '+GEN)
Fn('005790fc','ConstructElement','FAMILY_STEMS2 (reviewed stem); '+GEN)
Fn('00580133 005b1975 005baeac 005cbfc1 005d847a','distance','std::distance over a tree iterator, tag dispatch to the landed __distance; '+GEN+':template=std::distance')
Fn('0044f6a0 0044c160 00676ad0','FreeArrayAndClearFlag','frees the array, clears pointer and flag; '+GEN)
Fn(' '.join('004a8fb0 004abc00 004af240 004b65c0 004b83b0 00525df0 00564890 00566550 006f8fc0 0070d510 0073cf70 0073dec0 00754b90 007699e0 0078df30 007936c0 00cb6000'.split()),'DestroyPairMembers','FAMILY_STEMS2 (reviewed stem); '+GEN)
Fn('00655230 00cd23da 0042fc66','Attach',GEN+':template=CIVCountedPointer::Attach')
Fn('004347d0 00c46ed0','RoundToCoord','same code as the PDB function; no caller; '+GEN); K('00405f40','lowest of three equal functions keeps the PDB name (choice, not proof)')
for a in ('0051d2d0','004ae2f0'): Fn(a,'ForwardCall','FAMILY_STEMS2 (reviewed stem); '+GEN)
# --- CVectorMap::Sort / Update: every instance is in FableWin
def cvm(rowlist,Kt,V,why,cmp='CKeyPairCompareLess'):
    for a,fn in rowlist:
        if cmp=='CKeyPairCompareLess': c='V?$CKeyPairCompareLess@%s%s@@'%(Kt,V)
        else: c=cmp
        raw=[n for n in pdb if re.match(r'\?%s@\?\$CVectorMap@'%fn,n)]
        want=('CVectorMap',Kt,V)
        ok=[]
        for n in raw:
            try: cl=M.member(n)[2]
            except Exception: continue
            ar=cl[0][2]
            if ar[0]==M.R(Kt).type() and ar[1]==M.R(V).type(): ok.append((n,cl))
        assert len(ok)==1,(a,Kt,V,ok)
        n,cl=ok[0]; need=set(); q=P.nm(cl,need)
        DEC[a]=('cvm',(q,fn,need),n,'%s; the sort it calls works on elements of that size; FableWin instance (one PDB set)'%why)
SU=lambda s,u:[x for x in ((s,'Sort'),(u,'Update')) if x[0]]
cvm(SU('004d2600',None),'M','W4EConversationAttitude@@','the landed Update of the same map (004d2690) calls the same sort')
cvm(SU('005e3cb0',None),'W4EAnimComponent@@','V?$CIVCountedPointer@VCAnimComponentBase@@@@','the landed Update 005e3d30 calls the same sort')
cvm(SU('005e3d50','005e3d70'),'K','VCAnimationEntry@@','the landed SortAndTrim of this map calls the same sort')
cvm(SU('00681420',None),'W4EReactionSpeechType@@','J','the landed Update 00681440 calls the same sort')
cvm(SU('006bf700','006bf720'),'J','VCRegisteredMusicEntry@CMusicManager@@','CMusicManager::RegisterMusic 006be080 calls the same sort')
cvm(SU('00722070','007220c0'),'J','VCTextureLayer@CTCHeroMorph@@','the landed sort 00721fe0 names the element type')
cvm(SU('007442d0','007442f0'),'K','VCRegisteredModeInfo@CTCCreatureModeManager@@','CTCCreatureModeManager::RegisterModes 0073b130 calls the same sort')
cvm(SU('0076c180','0076c360'),'K','VC3DVector@@','CParticleUpdateParameters<unsigned long,unsigned long>::Update 0076c750 sorts the member at +4 (VectorParams) with it')
cvm(SU('0076c380','0076c6b0'),'K','V?$CParticleUpdateParamDesc@KK@NParticleEngine@@','the same Update sorts the member at +0x14 (UpdateParams) with it')
cvm(SU(None,'0081e1d0'),'W4EHeroMorphType@@','VCEntry@CParticleMorphs@@','CParticleMorphs::Add calls the same sort')
cvm(SU(None,'0086e070'),'K','VCTextureMorph@CRandomAppearanceMorph@@','CRandomAppearanceMorph members, 12-byte elements')
cvm(SU(None,'0086e090'),'J','VCSkeletalMorph@CRandomAppearanceMorph@@','the landed sort 0086dd80 names the element type')
cvm(SU(None,'00af3c10'),'VCCharString@@','VCRegisteredPSCInfo@NParticleEngine@@','the CPSCManager constructor 00af2970 calls the same sort')
# --- list destructors: ~_List_base below ~list in all 16 landed pairs
def lst(a,T_,which,ev):
    t=M.R(T_).type(); al=M.STD(M.T('allocator',t)); c=(M.T('_List_base' if which=='b' else 'list',t,al),'std')
    n=M.dtor(c); need=set(); DEC[a]=('lst',(P.nm(c,need),need,which),n,ev+'; ~_List_base lies below ~list in all 16 landed pairs; STLport names are in no PDB set: descriptive one-source')
lst('004405d0','VCScriptScreenText@NPlayerGui@@','b','calls the landed clear 0043fdf0 of this list'); lst('00440cb0','VCScriptScreenText@NPlayerGui@@','l','calls the same clear')
lst('00440d40','VCWideString@@','l','calls the landed clear 0043fe40; its lower twin 00440650 is ~_List_base')
lst('00512890','V?$CIntelligentPointer@VCThingAICreature@@@@','b','calls the landed clear 00510d40'); lst('005142e0','V?$CIntelligentPointer@VCThingAICreature@@@@','l','calls the same clear')
lst('007cbc20','U?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@','b','calls the landed clear 007cbb80; its upper twin 007cbc80 is ~list')
# --- classes with a table of their own
for a,c,ev in (('00c3d970','CCoda3DSource','table 012b5ab0; CCodaContext::Create calls it by this name'),('00c3f660','CSalMixerLimiterMMX','table 012b5d40'),('00c3f7b0','CSalMixerLimiterSSE2','table 012b5de0'),('00c573e0','CVtable_012b8e20','table 012b8e20, the landed name of that class; its caller says CGroupB_00c3ee10 and changes too')):
    Tk(a,[('C3DAnimationUtil',c)],'??0%s@@QAE@XZ'%c,ev)
for a,c in (('00c3f680','CSalMixerLimiterMMX'),('00c3f7f0','CSalMixerLimiterSSE2')):
    DEC[a]=('hand',None,'??1%s@@UAE@XZ'%c,'called by the deleting destructor in slot 0 of the class\'s table; the class\'s constructor is its neighbour')
# --- class renames (constructor / destructor selves without a class)
def Cl(a,old,stem,ev): Tk(a,[(old,stem+'_'+a)],selfn[a].replace(old+'@',stem+'_'+a+'@'),ev+'; '+GEN)
K('00450ba0','two callers (CThingBaseDef)')
for a in ('00a7dad0','00a7daf0'): Cl(a,'CThingComponentSet','FlaggedArray','frees the array, clears pointer and flag')
Cl('007f3de0','CDualArrayRecord','LightningArrays','frees two arrays, next to CCountedPointer<CLightningBranch>')
Cl('00768fa0','CObjectAugmentationSoundSet','NamedRecord','same code'); K('00765cc0','first of the two (choice, not proof)')
Cl('009bdfa0','CSubTitle','SubTitleOwner','same code'); K('009bde90','lies between the constructors and the deleting destructor of CSubTitle')
for a,b in (('00a70130','00a6f390'),('006fb460','004b86b0')): Cl(a,'pair','pair','same code, no caller'); 
K('00a6f390','called / first of the two'); K('004b86b0','first of the two (choice, not proof)')
Cl('00a7ef90','swap','swap','same code'); K('00a7d520','next to __unguarded_linear_insert of the same element'); Cl('008e3150','swap','swap','same code, icicle targeting'); K('008e2db0','first of the two (choice, not proof)')
Fn('00a4ab10','push_back','same code, no caller; '+GEN+':template=std::vector::push_back'); K('00a4a8c0','next to _M_insert_overflow of the same vector')
Fn('00a0d5f0','RemoveAllInputProcesses','same code, no caller; '+GEN); K('00a0d530','two callers')
Fn('009a0880','SetAsSubString','same code, no caller; '+GEN); K('0099ef40','five callers')
Fn('00a8d190','Clear','same code; '+GEN); K('00a03870','first of the two (choice, not proof)')
Fn('00a96ae0','erase','stand-in name, element of 8 bytes; '+GEN+':template=std::vector::erase')
Fn('0044ac20','DeleteIfSet','reviewed stem; '+GEN)
Fn('0085d680','fill','its caller 0085e570 is the _M_fill_insert of an element with a stand-in type; '+GEN+':template=std::fill')
K('0041c7e0','four callers'); Fn('00ad01f0','S_minimum','same code; '+GEN+':template=_Rb_tree_node_base::_S_minimum')
for a in ('00c9fe70','00ca1790'): DEC[a]=('hand',None,'@ilog@4','two file statics of the Vorbis library (res0.c, floor1.c): the name is right twice. The row must define it `static` or become a thin row of its file')
Fn('00c474b0','ScalarDeletingDestructor','calls 00c62340 (class with a stand-in name), in no table; '+GEN+':dtor-shape')
Tk('00711d70',[],None,'x'); del DEC['00711d70']
DEC['00711d70']=('hand',None,'??0CAnimSetList@@QAE@ABV0@@Z','CAnimSetList has a landed deleting destructor (0070b9b0); its implicit copy constructor is the list\'s code'); K('00711cb0','the list\'s own copy constructor')
K('004cbb80','next to the other constructor of the pair'); K('004ad460','three callers'); K('00a6b680','the other row (B claim 00b2ec80) takes another name')
O_={}   # open
for a,w in {'006a2ba0':'CThing','0080dec0':'CThing','0080e1a0':'CThing','006d4d10':'CThingAICreature'}.items(): O_[a]='converting constructor of CIntelligentPointer<%s> from another pointer class; no caller, and no PDB instance fits'%w
for a in ('004b6830','006c4ce0'): O_[a]='default constructor of CIntelligentPointer<CThing> twice, neither called; one address must be another class with the same table'
O_['0080def0']='pair<CIntelligentPointer<CThing>,int> constructor twice (the neighbours use pair<...,long>): the second type is not provable'
O_['00a2d050']='set<CCharString> constructor twice; no caller; key type not visible (header node 0x14)'
O_['00514620']='~_Rb_tree over a one-byte key?: the landed insert_unique says char, the caller CWorldMap::GetSoundThemesUsedInCurrentRegion passes set<unsigned long>'; O_['005159e0']='as 00514620 (the ~set)'
DEC['00765050']=('hand',None,'??1CClosedShapeBase@NShape@@UAE@XZ','lies directly below ??_GCClosedShapeBase 00765080, which stores the same table 0126a208 (its base\'s) and frees the same members')
Cl('00761bd0','CShape','ShapeBasePart','stores CShape\'s table; the real ~CShape is 00764f70: this is a derived class of the CTrack part of the file')
def text_of(a):
    k,p,new,ev=DEC[a]; T=open(src[a],encoding='utf-8',errors='surrogateescape').read()
    if k=='fn':
        u,n=renid(a,p); return (leafline(u,n) if u else None),n
    if k=='tok':
        u=T
        for x,y in p:
            pat=x if re.search(r'[\\(]',x) else r'\b%s\b'%x
            u,c=re.subn(pat,y,u)
        if '#include "engine/%s.h"'%(p[0][1]) in u and p[0][0] in T and '#include "engine/%s.h"'%p[0][0] in T: return None,new
        return leafline(u,new),new
    if k=='conv':
        com='// CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer<CVillageTaskBase>(CIntelligentPointer<%s>&) -- construct from a pointer to a derived task\n'%p
        return com+'// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n'%(new,a.upper(),ev)+CONV.replace('XXU',p),new
    if k=='cvm':
        q,fn,need=p; inc=[]
        for kw,parts in sorted(need,key=str):
            if parts[-1]=='std' or not isinstance(parts[-1],str) and parts[-1][1] in('CVectorMap','CKeyPairCompareLess'): continue
            pp=tuple(x if isinstance(x,str) else x[1] for x in parts)
            if pp[-1] in('CCharString','CVectorMap','CKeyPairCompareLess'): continue
            h=treewrite.head(pp); 
            if h: inc.append(h)
        body='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CVECTORMAP_SORT%s\n#define FABLE_RETAIL_STLP_SORT_FASTCALL\n#include "fable_string.h"\n#include "stlport/fable_containers.h"\n'%('')+''.join('#include "engine/%s"\n'%h for h in dict.fromkeys(inc))+'#include "engine/CVectorMap.h"\n'
        return '// %s::%s()\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n%s\ntemplate void %s::%s();\n'%(q,fn,new,a.upper(),ev,body,q,fn),new
    if k=='lst':
        q,need,w=p; inc=[]
        for kw,parts in sorted(need,key=str):
            if parts[-1]=='std': continue
            pp=tuple(x if isinstance(x,str) else x[1] for x in parts)
            if pp[-1] in('CCharString','CWideString'): inc.append('../fable_string.h'); continue
            h=treewrite.head(pp)
            if h: inc.append(h)
        m='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n'
        i=''.join('#include "%s"\n'%('fable_string.h' if h.startswith('..') else 'engine/'+h) for h in dict.fromkeys(inc))+'#include "stlport/fable_containers.h"\n'
        t='template %s::~%s();\n'%(q,'_List_base' if w=='b' else 'list')
        return '// %s destructor\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s\n// Name: %s.\n%s%s\n%s'%(q,new,a.upper(),ev,m,i,t),new
CONV='''class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer();                       // 0x00A01B10
    virtual ~CBaseIntelligentPointer();              // 0x00A01C10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CBaseObject* item);                // 0x00A01B90
private:
    CBaseObject* Item;
};
class CVillageTaskBase;
class XXU;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    template <class U> CIntelligentPointer(CIntelligentPointer<U>& other) { SetPItem(other.GetPItem()); }
};
template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(CIntelligentPointer<XXU>&);
'''
if __name__=='__main__':
    t0=time.time(); c=collections.Counter()
    for a in sorted(DEC):
        k,p,new,ev=DEC[a]
        if k in('keep','hand') : c[k]+=1; continue
        if (ARG and a not in ARG) : continue
        if not ARG and ('SH2',a) in proof.P and proof.P[('SH2',a)][2]=='equal': c['equal']+=1; continue
        if time.time()-t0>105: print('more'); break
        t,n=text_of(a)
        if not t: print(a,k,'no text'); proof.note('SH2',a,k,'no patch','',n or '',''); continue
        r=finish(a,n,t,'SH2',k); c[r.split()[0][:12]]+=1
        if not r.startswith('equal'): print(a,k,n[:80],r[:260])
    proof.save(); print(c)
