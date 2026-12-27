def one(a,c,sig,sym,vt,slot,body,desc,h,n,d=B,cst='',ret='',inc=''):
    w(a,f"""// {c}::{sig}{cst} -- {desc}
// Leaf: {sym}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} byte{'s' if n>1 else ''}, slot {slot} of the class table 0x{vt}.
// Name: {N}.
{d}{inc}#include "engine/{h}.h"
#pragma optimize("s", on)

{ret} {c}::{sig}{cst}
{{
{body}}}
""")
PA=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES\n#define FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME\n#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'
c=h='CTCParticleAttacher'; v='0124176C'
ctor('004de7fd',c,'CTCBase','00686800',v,h,38,'',': no particles yet',PA.replace('#include "fable_string.h"','#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // called: 0x004406D0\n#include "fable_string.h"',1))
dt('004e0bf6','004de7fd',c); gg('004e0bda','004de7fd',c,v); alloc('004e0bbd',c,'004de7fd',h,d=PA); cname('004de829',c,'004d4a43',v,h,d=PA); stat('004d4a43','004de829',c); itype('004de823',c,v,'TCI_PARTICLE_ATTACHER',6,h,d=PA)
NY=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES\n#define FABLE_RETAIL_CTHINGPHYSICAL\n#define FABLE_RETAIL_CTHINGGAMEOBJECT\n#define FABLE_RETAIL_CTHINGCREATUREBASE\n#define FABLE_RETAIL_NYMPH_ATTACK_PASS27\n#define FABLE_RETAIL_CTCNYMPH_LIFETIME\n#include "fable_string.h"\n#include "engine/CThingCreatureBase.h"\n'
c=h='CTCNymph'; v='01242AD4'
ctor('004e3325',c,'CTCBase','00686800',v,h,97,'',': no effects, no target',NY)
dt('004e33bb','004e3325',c); gg('004e339f','004e3325',c,v); alloc('004e3fef',c,'004e3325',h,d=NY); cname('004e338c',c,'004d617b',v,h,d=NY); stat('004d617b','004e338c',c); itype('004e3386',c,v,'TCI_NYMPH',6,h,d=NY)
one('004e339c',c,'HasFrameUpdate()','?HasFrameUpdate@CTCNymph@@UBE_NXZ',v,8,'    return true;\n','the component wants a call every frame',h,3,d=NY,cst=' const',ret='bool')

# CTCDayOrNightOnlySupport: the unit is compiled for speed; only the factory 004d4927 stands in the size unit of the registry
DN=B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29\n#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29\n#define FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME\n#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'
def speed0(a):
    t=open(f'src/{a}.cpp').read(); open(f'src/{a}.cpp','w').write(t.replace(', compiled for size',''))
def speed(a):
    t=open(f'src/{a}.cpp').read(); assert '#pragma optimize("s", on)\n' in t
    t=t.replace('#pragma optimize("s", on)\n','').replace(', compiled for size',''); open(f'src/{a}.cpp','w').write(t)
c=h='CTCDayOrNightOnlySupport'; v='01264D3C'
ctor('00702aa0',c,'CTCBase','00686800',v,h,32,'\n    , DayNightOrBoth(BOTH_DAY_AND_NIGHT)',': day and night by default',DN); speed('00702aa0')
gg('00702bf0','00702aa0',c,v); speed0('00702bf0'); alloc('004d4927',c,'00702aa0',h,d=DN)
itype('00702bc0',c,v,'TCI_DAY_OR_NIGHT_ONLY_SUPPORT',6,h,d=DN); speed('00702bc0')
cname('00702bd0',c,'-',v,h,25,d=DN) if 0 else w('00702bd0',f"""// {c}::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@{c}@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702BD0, 25 bytes, `ret 4`, slot 22 of the class table 0x{v}. StatGetClassTypeName is expanded; callee: CCharString::CCharString 0x0099EBF0.
// Name: {N}.
{DN}#include "engine/{h}.h"

CCharString {c}::GetClassTypeName() const
{{
    return StatGetClassTypeName();
}}
""")

# CTCEmoteIcon: a unit compiled for speed; the factory stands in the size unit of the registry
EM=B+'#define FABLE_RETAIL_CWIDESTRING\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR\n#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME\n#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'
c=h='CTCEmoteIcon'; v='01265ABC'
ctor('0071afe0',c,'CTCBase','00686800',v,h,93,'\n    , ActiveTimer(0)\n    , EmoteIcon(0)\n    , EmoteScale(0.0f)\n    , EmoteType(EMOTE_TYPE_NULL)\n    , EmotePriority(EMOTE_PRIORITY_NONE)\n    , EmoteAlpha(0xFF)\n    , Replaceable(true)\n    , Enabled(true)',': nothing is shown yet',EM); speed('0071afe0')
dt('0071b120','0071afe0',c); speed0('0071b120'); gg('0071b100','0071afe0',c,v); speed0('0071b100'); alloc('004d3c61',c,'0071afe0',h,d=EM)
itype('0071b0d0',c,v,'TCI_EMOTEICON',6,h,d=EM); speed('0071b0d0')
w('0071b0e0',f"""// {c}::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@{c}@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B0E0, 25 bytes, `ret 4`, slot 22 of the class table 0x{v}. StatGetClassTypeName is expanded; callee: CCharString::CCharString 0x0099EBF0.
// Name: {N}.
{EM}#include "engine/{h}.h"

CCharString {c}::GetClassTypeName() const
{{
    return StatGetClassTypeName();
}}
""")
t=open('src/0071afe0.cpp').read(); t=t.replace('??0CTCEmoteIcon@@QAE@AAVCThing@@@Z','??0CTCEmoteIcon@@AAE@AAVCThing@@@Z').replace("// Callee: CTCBase::CTCBase 0x00686800.","// Callees: CTCBase::CTCBase 0x00686800, CWideString::CWideString 0x0099AED0, CBaseClass::CBaseClass 0x0099A2D0."); open('src/0071afe0.cpp','w').write(t)

# more functions of the same classes; units compiled for speed
def fun(a,head,leaf,ret,d,incs,body,name=N):
    w(a,f"// {head}\n// Leaf: {leaf}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ret}\n// Name: {name}.\n{d}{incs}\n{body}")
EI='#include "engine/CTCEmoteIcon.h"\n'
ED=EM.replace(B,B+'#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE\n',1)
fun('0071ab10','CTCEmoteIcon::OnCreate() -- no emote is shown yet','?OnCreate@CTCEmoteIcon@@UAEXXZ','15 bytes, slot 5 of the class table 0x01265ABC.',EM,EI,'''void CTCEmoteIcon::OnCreate()
{
    ActiveTimer = 0;
    EmoteType = EMOTE_TYPE_NULL;
}
''')
fun('0071aa50','CTCEmoteIcon::SetActiveTimer(float) -- the time the emote stays, in seconds: -1 is for ever, 0 ends it','?SetActiveTimer@CTCEmoteIcon@@QAEXM@Z','85 bytes, thiscall, `ret 4`.\n// Callees: CTCBase::PeekComponent 0x00686D60, whose result is not used, and CMainGameComponent::ConvertSecondsToWF 0x00415FC1',EM.replace(B,B+'#define FABLE_RETAIL_CTCBASE_COMPONENT\n#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTSECONDSTOWF_DECL\n',1),EI+'#include "engine/CMainGameComponent.h"\n','''void CTCEmoteIcon::SetActiveTimer(float seconds)
{
    if (seconds == -1.0f)
        ActiveTimer = -1;
    else if (seconds == 0.0f)
        ActiveTimer = 0;
    else
        ActiveTimer = PeekComponent().ConvertSecondsToWF(seconds);
}
''')
fun('0071ac20','CTCEmoteIcon::SetAsDrawable(bool) -- lets the primitive go when the emote is not drawn any more','?SetAsDrawable@CTCEmoteIcon@@QAEX_N@Z','68 bytes, thiscall, `ret 4`. CEnginePrimitiveHandle::Clear is expanded.',EM,EI,'''void CTCEmoteIcon::SetAsDrawable(bool drawable)
{
    if (!drawable)
        PrimitiveHandle.Clear();
}
''')
fun('0071ac70','CTCEmoteIcon::SetEmoteText(EEmotePriority, const CWideString&, float, float) -- shows a text unless a more important emote is up; an empty text ends the emote','?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@1@ABVCWideString@@MM@Z','162 bytes, thiscall, `ret 10h`. CEnginePrimitiveHandle::Clear is expanded.\n// Callees: CWideString::operator!= 0x0099B150, the two CWideString::operator= 0x0099B7D0 0x0099B800, SetActiveTimer 0x0071AA50.',ED,EI,'''void CTCEmoteIcon::SetEmoteText(EEmotePriority priority, const CWideString& text, float activeTime, float scale)
{
    if (priority <= EmotePriority) {
        if (text != L"") {
            EmotePriority = priority;
            EmoteText = text;
            EmoteType = EMOTE_TYPE_TEXT;
            EmoteScale = scale;
            if (!PrimitiveHandle.IsNull())
                PrimitiveHandle.Clear();
            SetActiveTimer(activeTime);
        } else {
            EmotePriority = EMOTE_PRIORITY_NONE;
            EmoteText = L"";
            SetActiveTimer(0.0f);
        }
    }
}
''')
fun('0071af30','CTCEmoteIcon::FrameUpdate() -- counts the timer down (-1 is for ever); at 0 the primitive goes','?FrameUpdate@CTCEmoteIcon@@UAEXXZ','94 bytes, slot 9 of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.',ED,EI,'''void CTCEmoteIcon::FrameUpdate()
{
    if (ActiveTimer == -1)
        return;
    if (ActiveTimer != 0) {
        --ActiveTimer;
        return;
    }
    if (!PrimitiveHandle.IsNull()) {
        PrimitiveHandle.Clear();
        EmotePriority = EMOTE_PRIORITY_NONE;
    }
}
''')
fun('0071b040','CTCEmoteIcon::HandleMessage(const NTCMessages::CMessageBase&) -- message 1 lets the primitive go','?HandleMessage@CTCEmoteIcon@@UAEXABVCMessageBase@NTCMessages@@@Z','83 bytes, `ret 4`, slot 27 of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.',ED,EI+'#include "engine/NTCMessages_CMessageBase.h"\n','''void CTCEmoteIcon::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 1 && !PrimitiveHandle.IsNull())
        PrimitiveHandle.Clear();
}
''')
DI='#include "engine/CTCDayOrNightOnlySupport.h"\n'
fun('00702ac0','CTCDayOrNightOnlySupport::GetSectionNameSuffix(const CCharString&) const -- the name with the suffix of the day or of the night, or an empty string','?GetSectionNameSuffix@CTCDayOrNightOnlySupport@@QBE?AVCCharString@@ABV2@@Z','74 bytes, `ret 8`.\n// Callees: CCharString::CCharString 0x0099EBF0, operator+ 0x0099F570. Globals: DAY_ONLY_SUFFIX 0x013BAC18, NIGHT_ONLY_SUFFIX 0x013BAC1C.',DN.replace(B,B+'#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING\n',1),DI,'''CCharString CTCDayOrNightOnlySupport::GetSectionNameSuffix(const CCharString& name) const
{
    switch (DayNightOrBoth) {
    case DAY_ONLY:
        return name + DAY_ONLY_SUFFIX;
    case NIGHT_ONLY:
        return name + NIGHT_ONLY_SUFFIX;
    }
    return CCharString("", -1);
}
''')
fun('00702b10','CTCDayOrNightOnlySupport::OnInitialActivate() -- reads from the section name of the thing whether it is there by day, by night or always','?OnInitialActivate@CTCDayOrNightOnlySupport@@UAEXXZ','176 bytes, slot 6 of the class table 0x01264D3C.\n// Callees: CQuestManager::GetDayOrNightOnlyStringFromFullSectionName 0x004AF350, CBasicString<char>::Compare 0x00411570, CCharString::~CCharString 0x0099EAE0.\n// Globals: CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC, DAY_ONLY_SUFFIX 0x013BAC18, NIGHT_ONLY_SUFFIX 0x013BAC1C.',DN.replace(B,B+'#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY\n#define FABLE_RETAIL_CQUESTMANAGER\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_CQUESTMANAGER_DAYORNIGHTONLYSTRING\n#define FABLE_RETAIL_CTHING_MOREACCESS\n#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME\n#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_SET\n',1),DI+'#include "stlport/fable_map.h"\n#include "engine/CQuestManager.h"\n','''void CTCDayOrNightOnlySupport::OnInitialActivate()
{
    CCharString suffix = CQuestManager::Get().GetDayOrNightOnlyStringFromFullSectionName(ParentThing->GetSerialisationSectionName());
    if (suffix == DAY_ONLY_SUFFIX) {
        DayNightOrBoth = DAY_ONLY;
        return;
    }
    if (suffix == NIGHT_ONLY_SUFFIX) {
        DayNightOrBoth = NIGHT_ONLY;
        return;
    }
    DayNightOrBoth = BOTH_DAY_AND_NIGHT;
}
''')
NI='#include "engine/CTCNymph.h"\n'
fun('0080f210','CTCNymph::CheckIfCanAttack(long) -- the nymph can attack when it has flown around long enough since the frame','?CheckIfCanAttack@CTCNymph@@QAEXJ@Z','39 bytes, thiscall, `ret 4`. Callee: CWorld::GetFrame 0x0049D870. Global: CMainGameComponent::ConstantFPS 0x01375550.',NY.replace(B,B+'#define FABLE_RETAIL_CTCNYMPH_FLOATAROUND\n',1),NI+'#include "engine/CMainGameComponent.h"\n#include "engine/CWorld.h"\n','''void CTCNymph::CheckIfCanAttack(long frame)
{
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    long time = (CWorld::GetFrame() - frame) * framesPerSecond;
    if (time > PDef->FlyAroundTime)
        CanAttack = true;
}
''')
fun('0080f130','CTCNymph::GetRandomFlightHeight() -- a height between the two of the definition, in 1000 steps','?GetRandomFlightHeight@CTCNymph@@IAEMXZ','93 bytes. GFRandom is expanded.\n// Callees: CTCBase::GetWorld 0x00686A70, CWorld::GetWorldSeed 0x0049D810, GFROR13 0x00497890.',NY.replace(B,B+'#define FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS\n',1),NI+'#include "engine/CWorld.h"\n#include "engine/GFRandom.h"\n','''float CTCNymph::GetRandomFlightHeight()
{
    unsigned long* seed = GetWorld().GetWorldSeed();
    unsigned long random = GFRandom(1000, seed);
    float step = (PDef->MaxHeight - PDef->MinHeight) * 0.001f;
    return step * (float)random + PDef->MinHeight;
}
''')
fun('0080fd30','CTCNymph::GetShouldSummon() -- ready to summon, and the summon component of the thing has creatures left','?GetShouldSummon@CTCNymph@@QAE_NXZ','85 bytes. CThing::GetTC is expanded.\n// Callees: the component map\'s LowerBound 0x0040F020, CTCAISummon::GetNumberCanSummon 0x007FDF60.',NY.replace(B,B+'#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL\n',1),NI+'#include "engine/CTCAISummon.h"\n','''bool CTCNymph::GetShouldSummon()
{
    if (ReadyToSummon) {
        CTCAISummon* summon;
        if (ParentThing->GetTC(TCI_AI_SUMMON, &summon))
            return summon->GetNumberCanSummon() > 0;
    }
    return false;
}
''')
PD=PA.replace(B,B+'#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // clear() calls 0x004AC0F0\n',1)
PK='#include "engine/CTCParticleAttacher.h"\n#include "engine/CKillParticle.h"\n#include "stlport/fable_algorithm.h"\n'
fun('007f8b60','CTCParticleAttacher::HandleMessage(const NTCMessages::CMessageBase&) -- message 5 kills the particles and attaches new ones','?HandleMessage@CTCParticleAttacher@@UAEXABVCMessageBase@NTCMessages@@@Z','67 bytes, `ret 4`, slot 27 of the class table 0x0124176C.\n// Callees: std::for_each 0x007F8760, vector::erase 0x004AC0F0, AttachParticles 0x007F8890. The first two are the body of DetachParticles 0x007F8860.',PD,PK+'#include "engine/NTCMessages_CMessageBase.h"\n','''void CTCParticleAttacher::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 5) {
        std::for_each(ParticleList.begin(), ParticleList.end(), CKillParticle());
        ParticleList.clear();
        AttachParticles();
    }
}
''')
fun('007f8860','CTCParticleAttacher::DetachParticles() -- kills the particles and empties the list','?DetachParticles@CTCParticleAttacher@@QAEXXZ','47 bytes. Calls at 0x00641474, 0x00773576, 0x007DE6AE, 0x007DF01B and 0x008CD010.\n// Callees: std::for_each 0x007F8760, vector::erase 0x004AC0F0.',PD,PK,'''void CTCParticleAttacher::DetachParticles()
{
    std::for_each(ParticleList.begin(), ParticleList.end(), CKillParticle());
    ParticleList.clear();
}
''')
fun('007f8b50','CTCParticleAttacher::OnInitialActivate() -- attaches the particles when there are none yet','?OnInitialActivate@CTCParticleAttacher@@UAEXXZ','14 bytes, slot 6 of the class table 0x0124176C. It ends with a jump to AttachParticles 0x007F8890.',PA,'#include "engine/CTCParticleAttacher.h"\n','''void CTCParticleAttacher::OnInitialActivate()
{
    if (ParticleList.empty())
        AttachParticles();
}
''')
fun('007f8760','std::for_each over a range of CIntelligentPointer<CThing> with CKillParticle -- kills each thing that is still there (STLport 4.6 _algo.h)','??$for_each@PAV?$CIntelligentPointer@VCThing@@@@VCKillParticle@@@std@@YI?AVCKillParticle@@PAV?$CIntelligentPointer@VCThing@@@@0V1@@Z','58 bytes, `ret 8`: the result pointer in ecx, the range in edx and on the stack.\n// Calls at 0x007F8877 (DetachParticles 0x007F8860), 0x007F8B2A (AttachParticles 0x007F8890) and 0x007F8B84 (HandleMessage 0x007F8B60).\n// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80.',B+'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_STLP_FOR_EACH_BODY\n','#include "engine/CKillParticle.h"\n#include "stlport/fable_algorithm.h"\n','template CKillParticle FABLE_FASTCALL std::for_each(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CKillParticle);\n','no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The function object is in FableWin.pdb and Ego_d.pdb')
fun('0080fd90','CTCNymph::OnInitialActivate() -- fetches the definition of the nymph and sets the flight back to its start','?OnInitialActivate@CTCNymph@@UAEXXZ','108 bytes, slot 6 of the class table 0x01242AD4.\n// Callees: CTCBase::OnInitialActivate 0x00686870, CDefClassBase::GetSubDef<CNymphDef> 0x0080FE60, vector<C3DVector>::resize 0x0075C040.',NY.replace(B,B+'#define FABLE_RETAIL_CTHINGBASEDEF\n#define FABLE_RETAIL_CCARDINALSPLINE_SETCONTROLPOINTSIZE\n',1),'#include "engine/CThingBaseDef.h"\n'+NI,'''void CTCNymph::OnInitialActivate()
{
    CTCBase::OnInitialActivate();
    ParentThing->GetPBaseDef()->GetSubDef(&PDef);
    CanAttack = true;
    ReadyToAttack = false;
    ReadyToSummon = false;
    LastTargetTick = 0;
    HasBeenInLimbo = false;
    FlyingAround = false;
    HasSpline = false;
    BeenHit = false;
    FadeCounter = 0;
    TotalFadeTime = 0;
    FlightSpline.SetControlPointSize(5);
}
''')
fun('0071ae90','CTCEmoteIcon::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- draws the icon or the text while the timer runs, else the primitive goes','?DrawPreparePrimitivesForRendering@CTCEmoteIcon@@UAEXABVCEnginePrimitivePrepareInfo@@@Z','147 bytes, `ret 4`, a slot of the class table 0x01265ABC. CEnginePrimitiveHandle::Clear is expanded.\n// Callees: CPlayerGui::IsOpen 0x004374F0, CTCEmoteIcon::DrawEmoteTypeIcon 0x0071AD20, CTCEmoteIcon::DrawEmoteTypeText 0x0071AB20.',ED.replace(B,B+'#define FABLE_RETAIL_CPLAYERGUI\n#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26\n#define FABLE_RETAIL_CTHING_LOADSINGLE\n#define FABLE_RETAIL_CTHING_ISPLACED\n#define FABLE_RETAIL_CTHING_DRAWABLE\n',1),EI+'#include "engine/CPlayerGui.h"\n#include "engine/CTBaseSingletonNoDefaultAlloc.h"\n','''void CTCEmoteIcon::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (ActiveTimer != 0 && Enabled && CPlayerGui::Get().IsOpen() && ParentThing->DrawIsDrawable()) {
        if (EmoteType == EMOTE_TYPE_ICON) {
            DrawEmoteTypeIcon(info);
            return;
        }
        if (EmoteType == EMOTE_TYPE_TEXT) {
            DrawEmoteTypeText(info);
            return;
        }
    }
    PrimitiveHandle.Clear();
}
''')
fun('0071ab20','CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo&) const -- the text over the head of a thing that is near the centre of detail','?DrawEmoteTypeText@CTCEmoteIcon@@ABEXABVCEnginePrimitivePrepareInfo@@@Z','244 bytes, `ret 4`. It draws within 24 units (576 = 24 * 24).\n// Callees: CTCBase::PeekWorld 0x00686A80, CThing::GetPos 0x004C73D0, CWorld::GetGameLODCentre (slot 8), CTCGraphicAppearance::GetStaticFocalPosIfLoaded 0x004C11F0,\n// CTCBase::PeekComponent 0x00686D60, CEnginePrimitiveText 0x004C3120, CIEngine::AddPrimitive (slot 20), ~CWideString 0x0099B510.\n// Global: g_EmoteTextHeight 0x01381044 (descriptive name).',ED.replace(B,B+'#define FABLE_RETAIL_STEALTH_DRAW\n#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_ZYX\n#define FABLE_RETAIL_CWORLD\n#define FABLE_RETAIL_CTCBASE_COMPONENT\n#define FABLE_RETAIL_CRGBCOLOUR\n#define FABLE_RETAIL_CIENGINE\n#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL\n',1),EI+'#include "engine/CWorld.h"\n#include "engine/CMainGameComponent.h"\n#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"\n#include "engine/EEngineInterpolationSet.h"\n#include "engine/CEnginePrimitiveText.h"\n#include "engine/CEnginePrimitivePrepareInfo.h"\n#include "engine/CIEngine.h"\n\nextern float g_EmoteTextHeight;                                          // 0x01381044\n','''void CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo& info) const
{
    const CWorld& world = PeekWorld();
    const C3DVector& pos = ParentThing->GetPos();
    if ((world.GetGameLODCentre() - pos).GetSquaredMagnitude() < 576.0f) {
        C3DVector focal;
        if (ParentThing->GetTCGraphicAppearance()->GetStaticFocalPosIfLoaded(focal)) {
            focal.Z += g_EmoteTextHeight;
            const CFontBank& font = PeekComponent().PeekDebugFont();
            CEnginePrimitiveText text(ParentThing->GetUniqueID(), focal, EmoteScale * 1.4f, EmoteText, font, CRGBColour(255, 255, 255, 255), true,
                                      ENGINE_INTERPOLATION_SET_ALWAYSUPDATE);
            info.Engine.AddPrimitive(text);
        }
    }
}
''')
