# spec6.py: read by gen6.py: what each class needs beside the values taken from Fable.exe
DRV='CTCDriverBase::CTCDriverBase(CThing& thing) : CTCBase(thing) { Instead("driver+", this); }\n'
CAM='CTCCameraPointDefinitionBase::CTCCameraPointDefinitionBase(CThing& thing) : CTCBase(thing) { Instead("camera+", this); }\n'
SPECIAL={
'??0CTCDriverBase@@':DRV,'??0CTCCameraPointDefinitionBase@@':CAM,
'??0CTCCameraPointShapeActivationBase@@':CAM+'CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase(CThing& thing) : CTCCameraPointDefinitionBase(thing) { Instead("shape+", this); }\n',
'??0CTCSmashableBase@@':'CTCSmashableBase::CTCSmashableBase(CThing& thing) : CTCBase(thing) { Instead("smashable+", this); }\n',
'??1CTCSmashableBase@@':'CTCSmashableBase::~CTCSmashableBase() { Log("smashable-", this); g_quiet = true; }\n',
'??0CBaseIntelligentPointer@@':'CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { Log("ptr+", this); }\n',
'??1CBaseIntelligentPointer@@':'CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }\n',
'??0CCharString@@QAE@XZ':'CCharString::CCharString() { Log("string+", this); }\n','??1CCharString@@':'CCharString::~CCharString() { Log("string-", this); }\n',
'??0CCharString@@QAE@PBDJ@Z':'CCharString::CCharString(const char*, long) { }\n',
'??0CCharString@@QAE@ABV0@@Z':'CCharString::CCharString(const CCharString&) { }\n','??0CWideString@@QAE@ABV0@@Z':'CWideString::CWideString(const CWideString&) { }\n',
'??1CWideString@@':'CWideString::~CWideString() { Log("wide-", this); }\n',
'??0CBase@NHeroInformationScreens@@':'NHeroInformationScreens::CBase::CBase() { Log("screen+", this); }\n',
'??1CBase@NHeroInformationScreens@@':'NHeroInformationScreens::CBase::~CBase() { }\n',
'??0CTCInventoryBase@NInventory@@':'NInventory::CTCInventoryBase::CTCInventoryBase(CThing& thing) : CTCBase(thing) { Instead("inventory+", this); }\n',
'??1CTCInventoryBase@NInventory@@':'NInventory::CTCInventoryBase::~CTCInventoryBase() { Log("inventory-", this); g_quiet = true; }\n',
'??0CTCCreatureGroup@@':'CTCCreatureGroup::CTCCreatureGroup(CThing& thing) : CTCBase(thing) { Instead("group+", this); }\n',
'??1CTCCreatureGroup@@':'CTCCreatureGroup::~CTCCreatureGroup() { Log("group-", this); g_quiet = true; }\n',
'?SetCutscenePauseBehaviour@CThing@@':'void CThing::SetCutscenePauseBehaviour(ECutsceneBehaviour behaviour) { CHECK((void*)this == (void*)g_thing); sprintf(g_log + strlen(g_log), "pause%d ", (int)behaviour); }\n',
'?SetForceFrameUpdate@CThing@@':'void CThing::SetForceFrameUpdate(bool force) { CHECK((void*)this == (void*)g_thing); sprintf(g_log + strlen(g_log), "force%d ", (int)force); }\n',
'?RegisterComponent@CTCGraphicAppearance@':'void NGraphicAppearance::CTCGraphicAppearance::RegisterComponent(CAGraphicAppearanceComponent& component) { CHECK((void*)this == (void*)g_blob); Log("register+", &component); }\n',
'?UnregisterComponent@CTCGraphicAppearance@':'void NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent(CAGraphicAppearanceComponent& component) { CHECK((void*)this == (void*)g_blob); Log("unregister+", &component); }\n',
}
def tsplit(t):
    A=[];d=0;c=''
    for ch in t:
        d+=(ch in '<(')-(ch in '>)')
        if ch==',' and d==0: A.append(c.strip()); c=''
        else: c+=ch
    return A+[c.strip()]
WR=[]
def wr(full):               # VC7.1 writes a specialized constructor only where the file uses it
    WR.append(1); return f'void Write{len(WR)}() {{ new (g_blob) {full}; }}\n'
def container(s):          # stand-ins of STLport constructors and destructors
    if s.startswith('?_M_erase@?$_Rb_tree@'):
        undn([s]); q=clean(und[s]); i=q.index('std::_Rb_tree<'); d=0
        for k in range(i,len(q)):
            d+=(q[k]=='<')-(q[k]=='>')
            if d==0 and q[k]=='>': break
        full=q[i:k+1]; arg=q[q.index('::_M_erase(')+11:-1]
        return f'template<> void {full}::_M_erase({arg} node) {{ CHECK(node == (void*)0x77); Log("erase", this); }}\n'
    m=re.match(r'\?\?([01])\?\$(map|list|vector|_Rb_tree|_List_base)@',s)
    if not m: return None
    undn([s]); t=clean(und[s]); i=t.index('std::'+m[2]+'<'); j=i+len('std::'+m[2]); d=0
    for k in range(j,len(t)):
        d+=(t[k]=='<')-(t[k]=='>')
        if d==0: break
    full=t[i:k+1]; fix=lambda x: re.sub(r'>(?=>)','> ',re.sub(r'>(?=>)','> ',x)); A=[fix(x) for x in tsplit(full[full.index('<')+1:-1])]; full=fix(full)
    if m[1]=='0':
        if m[2]=='map': return f'template<> {full}::map() : _M_t({A[2]}(), {A[3]}()) {{ Log("map+", this); }}\n'+wr(full)
        if m[2]=='list': return f'template<> {full}::list(const {A[1]}& a) : std::_List_base<{A[0]}, {A[1]} >(a) {{ Log("list+", this); }}\n'+wr(full)
    n={'vector':'vector-','_Rb_tree':'tree-','_List_base':'list-','map':'map-','list':'list-'}[m[2]]
    x=''
    if m[2]=='vector': WR.append(1); x=f'void Write{len(WR)}({full}* p) {{ delete p; }}\n'
    return f'template<> {full}::~{m[2]}() {{ Log("{n}", this); }}\n'+x
_def=define
def define(s,c,chain):
    x=container(s)
    if x: return x
    sh=c.split('::')[-1]
    if s.startswith('??1'+sh+'@'): return next((v for k,v in SPECIAL.items() if s.startswith(k)),f'{c}::~{sh}() {{ Log("own-", this); g_quiet = true; }}\n')
    return _def(s,c,chain)
_lab=label
def label(t,off):
    s=slf.get(t,'')
    if t not in LAB and t not in LABEXTRA:
        for k,v in(('??0?$map@','map+'),('??1?$_Rb_tree@','tree-'),('??0?$list@','list+'),('??1?$_List_base@','list-'),('??1?$vector@','vector-'),('??1CTC','own-')):
            if s.startswith(k): LABEXTRA[t]=v
    if not s and t not in LAB and t not in LABEXTRA:
        for k,v in(('::~_List_base','list-'),('::~_Rb_tree','tree-'),('::~vector','vector-'),('::_M_erase','erase')):
            if k in CAND.get(t,''): LABEXTRA[t]=v
    if s and t not in LAB and t not in LABEXTRA and CUR and has(CUR[0],s): return ''          # library code that the row's object has itself: it runs, it is no stand-in
    return _lab(t,off)
CUR=[]; CAND={int(l.split('\t')[0],16):l.split('\t')[1] for l in open(W+'oracles/auto-re-candidates.tsv') if re.match('[0-9a-f]{8}\t',l)}
LABEXTRA.update({0x4e4082:'map+',0x4df7ff:'map+',0x4db72d:'list+',0x7eebe0:'smashable+',0x4406d0:'vector-'})
SIZE.update({0x4e4082:12,0x4df7ff:12,0x4df81d:12,0x4e76df:12,0x4db72d:4,0x7eebe0:0x18,0x4d3a03:0x40,0x75c180:0x40,0x579b0a:12,0x57a0e8:12,0x57a106:12,0x57986e:12,0x579842:12,0x5792bf:4})
EXTRALOG={0x99a2d0:lambda x:'',0x99a2e0:lambda x:'',0x4bd390:lambda x:f'register+{x[2][0]-OBJ:x} ',0x4c0000:lambda x:f'unregister+{x[2][0]-OBJ:x} ',0x4c78a0:lambda x:f'pause{x[2][0]} ',0x4c7c60:lambda x:f'force{x[2][0]&0xff} '}
BASES={}; OWN={}; SKIP=set(); ALIAS={}
S_=lambda c,size,base=12,**k: dict(c=c,size=size,base=base,**k)
GMD=lambda t: '''#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
'''+t
GA={0x64:THING+0x800}; GS='    At<void*>(g_thing, 0x64) = g_blob;                               // CThing::PTCGraphicAppearance\n'
SPEC={
'004d3a03':S_('CTCCameraPointShapeActivationBase',0x40,0x40,direct=1),'004d3a73':S_('CTCCameraPointFixedPoint',0x50,0x40),'004d3ab5':S_('CTCCameraPointFixedDolly',0x40,0x40),'004d3af4':S_('CTCCameraPointTrack',0x54,0x40),
'004d3b41':S_('CTCCameraPointGeneralCase',0x54,0x40),'004d3b9f':S_('CTCCameraPointDead',0x40,0x40),'004d8193':S_('CTCCameraPointBuilding',0x44,0x40),'0075cc60':S_('CTCCameraPointScripted',0x88,0x40),'0075dd10':S_('CTCCameraPointScriptedSpline',0xcc,0x40),
'004d3f10':S_('CTCDNone',0xc),'004d41f6':S_('CTCDNavigationSeed',0xc),'004d4260':S_('CTCDInternalMarker',0xc),'004d42b2':S_('CTCDRegionEntrance',0x10),'004d812a':S_('CTCDCameraPoint',0x14),
'004daea9':S_('CTCInventoryItem',0x28),'004db024':S_('CTCSmashableBarrier',0x18,0x18),'004dc6ba':S_('CTCSmashableWindow',0x18,0x18),'007eebe0':S_('CTCSmashableBase',0x18,direct=2),
'004e079c':S_('CTCDHeroSuit',0x1c),'004e30e7':S_('CTCDExplosion',0x78),'004e3401':S_('CTCDExplosiveTrail',0x30),'004e5c2f':S_('CTCCreatureGroup',0x24),'004e5f18':S_('CTCCreatureGroupTag',0x38,0x24,pre=GMD),
'004e7cc3':S_('CTCInventoryClothing',0x170,0x130),'0057832d':S_('CTCInventoryExperience',0x270,0x130),'00606d20':S_('CTCInventoryMap',0x258,0x130,g='00619f50'),'0061a420':S_('CTCInventoryQuests',0x188,0x130),
'006dff30':S_('CTCDParticleEmitter',0x48),'00778fa0':S_('CTCDRegionExit',0x38),'00784b30':S_('CTCCreatureGroupBoastingCrowd',0x48),
'00731d40':S_('CTCSpotLight',0x2c,g='00732690',thing=GA,setup=GS),'004df14b':S_('CTCDPhysicalObstruction',0x50,g='004e15f0'),'0077c3e0':S_('NGraphicAppearance::CTCGraphicAppearanceSprite',0x30,g='0077c7e0',thing=GA,setup=GS),
}
