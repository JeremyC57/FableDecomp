from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
def d(*L): return ''.join('#define FABLE_RETAIL_%s\n'%x for q in L for x in q.split())
def i(*L): return ''.join('#include "%s"\n'%(x if '/' in x or x.startswith('fable') or x.startswith('rebuild') else 'engine/%s.h'%x) for q in L for x in q.split())
e('006f9430',('const CEvent* end=i->second.end();','const CEvent* end=e+i->second.size();'))
e('00786e40',(d('CCHARSTRING CTCBASE'),'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n'+d('CCHARSTRING CTCBASE')))
e('00675be0',('#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CTOR_ONE\n','#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CTOR_ONE\n#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL\n'))
UP='#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE\n'
e('00793a80',('#define FABLE_RETAIL_CTCBASE\n',UP+'#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#define FABLE_RETAIL_CTCBASE\n'))
for a in('0078f6e0','00794c10'): e(a,('#define FABLE_RETAIL_DIVINE_FINALCLEANUP\n',UP),('#define FABLE_RETAIL_CTCSPECIALABILITIES_TURNCOAT\n',''),('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n'))
R('00810f30','''NEntityEvents::CEventHitBase::GetBuildupTime() const -- the build-up time of the shot that hit
Retail: Fable.exe (TLC, VC7.1) function @ 0x00810F30, length 7 bytes. Caller: CGameScriptThing::MsgIsHitByWithProjectileWeapon (0x008D16A4).''',d('CINTELLIGENTPOINTER CTHING NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE')+i('CThing NEntityEvents_CEventHitBase')+'''
float NEntityEvents::CEventHitBase::GetBuildupTime() const
{
    return PHitParams->ShotBuildupTime;
}
''')
R('00813c50','''CTCBoastingPodium::OnHeroBoast(long boast_id, CThingCreatureBase& hero) -- a live hero made a boast: pay its cost out of the hero's money, mark the boast as made and count one boasting position fewer
Retail: Fable.exe (TLC, VC7.1) function @ 0x00813C50, length 168 bytes (+ int3 padding), `ret 8`.
Callees: CCharString(const char*, long) @ 0x0099EBF0 (the by-value "" script names), CQuestManager::GetBoast(long, CCharString) @ 0x004AF7A0 and
CQuestManager::SetBoastAsMade(long, CCharString) @ 0x004B1A80 on CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC,
CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inside the expanded GetTC), CTCHeroStats::AddMoney(long, bool) @ 0x0057B327.
Shape: the quest manager is read into a local before each call's arguments (inline helpers); each by-value CCharString is built straight in its argument slot
(`push ecx ; mov ecx,esp`); the hero's address is tested although it is a reference.''','''#include "fable_compiler.h"
'''+d('CTHING CCHARSTRING CTCBASE DEF_CLASS_BASE CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE BASE_OBJECT CTCBOASTINGPODIUM_ONHEROBOAST_ONE')+i('CThingCreatureBase CVectorMap CCountedPointer CTCBoastingPodium')+'''
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& FABLE_FASTCALL Get() { return *PClass; }               // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};

class CQuestManager { public:
    class CBoast { public:                      // Ego_r.pdb CQuestManager::CBoast
        long ID;                                // +0x00
        long Cost;                              // +0x04
        long Reward;                            // +0x08
    };
    CBoast* GetBoast(long id, CCharString scriptName);          // 0x004AF7A0
    void SetBoastAsMade(long id, CCharString scriptName);       // 0x004B1A80
};

FABLE_FORCEINLINE CQuestManager::CBoast* GetBoast(long id)
{
    CQuestManager* questManager = (&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get());
    return questManager->GetBoast(id, "");
}

FABLE_FORCEINLINE void SetBoastAsMade(long id)
{
    CQuestManager* questManager = (&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get());
    questManager->SetBoastAsMade(id, "");
}

class CTCHeroStats {
public:
    void AddMoney(long amount, bool showMessage);   // 0x0057B327
};

void CTCBoastingPodium::OnHeroBoast(long boast_id, CThingCreatureBase& hero)
{
    if (&hero && !hero.IsDead()) {
        CQuestManager::CBoast* boast = GetBoast(boast_id);
        if (boast && hero.HasTC(TCI_HERO_STATS))
            ((CTCHeroStats*)&hero.GetTC(TCI_HERO_STATS))->AddMoney(-boast->Cost, true);
    }
    SetBoastAsMade(boast_id);
    --LastPositionsWithBoastCount;
}
''')

R('0081e4f0','''CFileFormatBrush::ConvertFromOld(const COldFileFormatBrush* old_thing) -- take over the old record's area, script name (snprintf + forced terminator), creation time and pattern; clear the three thing counts
Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E4F0, length 90 bytes; one caller, CReplaceSerialise<CFileFormatBrush, COldFileFormatBrush>::ConvertPreviousUnknownVersionUp 0x00825590.
Callees: _snprintf @ 0x00BFEB96 (__cdecl, "%s" @ 0x012724BC).
Shape: the 16-byte area is copied through two `lea` bases; the name's last byte is cleared from the `xor eax,eax` register that also feeds the three trailing zero stores;
the two words at +0x35 / +0x39 are moved as dwords.''','''
extern "C" int __cdecl _snprintf(char* buffer, unsigned int count, const char* format, ...);
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMATBRUSH_CONVERTFROMOLD_ONE
#include "engine/CFileFormatBrush.h"

#pragma pack(push, 1)
class COldFileFormatBrush : public CBaseSerialise<COldFileFormatBrush, 1> {    // Ego_r.pdb, 61 bytes
public:
    C2DBoxI GameArea;                                  // +0x05
    char    ScriptName[32];                            // +0x15
    float   CreationTimeSeconds;                       // +0x35
    long    CreationPattern;                           // +0x39
};
#pragma pack(pop)

void CFileFormatBrush::ConvertFromOld(const COldFileFormatBrush* old_thing)
{
    GameArea = old_thing->GameArea;
    _snprintf(ScriptName, sizeof(ScriptName), "%s", old_thing->ScriptName);
    ScriptName[sizeof(ScriptName) - 1] = 0;
    CreationTimeSeconds = old_thing->CreationTimeSeconds;
    CreationPattern = old_thing->CreationPattern;
    NumberOfThingsToMove = 0;
    NumberOfThingsToDelete = 0;
    NumberOfThingsToAdd = 0;
}
''')
OB=d('CCHARSTRING CCLASS DEF_CLASS_BASE CTHING CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT CINTELLIGENTPOINTER CTCBASE STLP_LIST CTCTHINGOWNER')
R('0082dd90','''CThingBuilding::IsLockable() const -- the building owns at least one live thing that has a door component
Retail: Fable.exe (TLC, VC7.1) function @ 0x0082DD90.
Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (const, inside the expanded PeekTC), CBaseIntelligentPointer::GetPItem @ 0x00A01B50.''',OB+d('MINION_CRIMINAL_UPDATE_PASS24')+i('fable_string.h CThingBuilding CTCThingOwner')+'''
bool CThingBuilding::IsLockable() const
{
    const CTCThingOwner* owner;
    if (PeekTC(TCI_THING_OWNER, &owner)) {
        long count = 0;
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = things.begin(); it != things.end(); ++it)
            if ((*it).Get() && !(*it).Get()->IsDead() && (*it).Get()->HasTC(TCI_DOOR))
                ++count;
        return count > 0;
    }
    return false;
}
''')
R('0082de20','''CThingBuilding::IsLocked() const -- the building has doors and every one of them is shut and at rest
Retail: Fable.exe (TLC, VC7.1) function @ 0x0082DE20, length 203 bytes (+ int3 padding). Called from seven AI sites (0x00926D9F .. 0x00931A71).
Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound, const @ 0x004365B0 (the building's CTCThingOwner) and non-const @ 0x0040F020 (each thing's CTCDoor),
CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times per element).
Shape: the loop of 0x0082DD90 with a checked GetTC on each element; the count is bumped before the three flag bytes are tested (+0x12, +0x13, +0x10).''',OB+d('MINION_CRIMINAL_UPDATE_PASS24 CTCDOOR')+i('fable_string.h CThingBuilding CTCThingOwner CTCDoor')+'''
bool CThingBuilding::IsLocked() const
{
    const CTCThingOwner* owner;
    CTCDoor* door;
    if (PeekTC(TCI_THING_OWNER, &owner)) {
        long count = 0;
        const std::list<CIntelligentPointer<CThing> >& things = owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = things.begin(); it != things.end(); ++it) {
            if ((*it).Get() && !(*it).Get()->IsDead() && (*it).Get()->GetTC(TCI_DOOR, &door)) {
                ++count;
                if (door->Opening || door->Closing || door->CurrentOpen)
                    return false;
            }
        }
        return count > 0;
    }
    return false;
}
''')
AIC=d('CTHING_ORIGINAL_VTABLE BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE')
R('008300f0','''CThingAICreature::GetWaveWithInformation() const
Retail: Fable.exe (TLC, VC7.1) function @ 0x008300F0: bit 4 of the byte at +0x1C8.''',AIC+d('CTHINGAICREATURE_GETWAVEWITHINFORMATION_DECL')+i('fable_string.h CThingAICreature')+'''
bool CThingAICreature::GetWaveWithInformation() const
{
    return WaveWithInformation;
}
''')
R('00863260','''CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
Retail: Fable.exe (TLC, VC7.1) function @ 0x00863260.''',d('CTHINGBODYREORIENTER_SETSTILLCHECKINGFORREORIENTATIONANGLE_ONE')+i('CThingBodyReorienter')+'''
void CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
{
    StillCheckingForNewBodyReorientationAngle = checking;
}
''')
R('0086bde0','''CEntryLayers_0086bde0::PushEntry(long layer, long a, long b) -- append a fresh body-part mesh {a, b, empty texture map} to the mesh array of layer `layer`
Retail: Fable.exe @ 0x0086BDE0, 83 bytes (`ret 0Ch`).
Callees: std::vector<CRandomAppearanceMorph::CBodyPartMesh>::push_back @ 0x0086E880, free 0x00BFEA14 (the temporary's map storage).
Identity: no direct callers, so the owner's name is descriptive; `this` starts with the array of arrays (`lea edx,[eax+eax*2] ; lea ecx,[first+edx*4]`).
Shape: the element is a temporary in the 0x18-byte frame; its inline destructor frees the map storage when non-null.''',d('CDEFSTRINGTABLE CCHARSTRING STLP_VECTOR STLP_VECTOR_PUSHBACK_OUTOFLINE CRANDOMAPPEARANCEMORPH_CBODYPARTMESH_CTOR_ONE')+i('CRandomAppearanceMorph')+'''
struct CEntryLayers_0086bde0 {
    CArray<CArray<CRandomAppearanceMorph::CBodyPartMesh> > m_layers;     // +0x00

    void PushEntry(long layer, long a, long b);
};

void CEntryLayers_0086bde0::PushEntry(long layer, long a, long b)
{
    m_layers[layer].push_back(CRandomAppearanceMorph::CBodyPartMesh(a, b));
}
''')
