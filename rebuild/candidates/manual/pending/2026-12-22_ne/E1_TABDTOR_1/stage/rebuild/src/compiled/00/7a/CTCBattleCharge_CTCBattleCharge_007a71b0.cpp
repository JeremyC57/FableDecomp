// CTCBattleCharge::CTCBattleCharge(CThing* parent) -- set up the battle-charge component: members cleared, its special-ability def fetched, a player's spell-cast state switched to charge mode, the spell level read from the inventory abilities, then Reset and the creature's current action finished
// Leaf: ??0CTCBattleCharge@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCBattleCharge@@QAE@AAVCThing@@@Z).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x007A71B0, 448 bytes (`ret 4`). Vtable 0x0126CBFC (CTCBattleCharge, RTTI). Callees: CTCBase(CThing*) @ 0x00686800,
// CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (CIntelligentPointer<CThing> vtable 0x01238C6C),
// CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0, CGameDefinitionManager::Get @ 0x0044C6B0,
// CDefinitionManager::GetGlobalIndexFromClassIndex @ 0x009AD390, GetDef<CSpecialAbilitiesBattleChargeDef> @ 0x007A90F0,
// CVectorMap LowerBound @ 0x0040F020 / const @ 0x004365B0 (inlined GetTC 0xA7 / 0x6F), CThing::GetPlayer @ 0x004C7A30,
// the player's 10-byte forwarder @ 0x00487170 (calls 0x006345C0 with 0x12, 0), CTCInventoryAbilities::GetAbilityLevel
// @ 0x005EDE93, CTCBattleCharge::Reset @ 0x007A6F00, CThingCreatureBase::FinishCurrentAction @ 0x00662650.
// Layout: Ego_r.pdb CTCBattleCharge up to RightFeetEffect +0x60 / PoseDelay +0x68 (PTarget +0xc, PDef +0x14, CollidedThing
// +0x24, DashDistance +0x3c, SpellLevel +0x40, PItemRemoved +0x44, RadiusOfEffect +0x4c, ShieldEffect +0x50); retail
// PeopleHit is a 12-byte STLport vector (+0x70), so DisplacementVector +0x7c, FakeCollideWithSomething +0x89,
// ChargeDelayFrameCount +0x8c, CompletedExitModes +0x90 sit 4 below the PDB. The thing's type byte +0x10 (2 = creature).
// Shape: the landed CTCWillEnflame/CTCForcePushPower constructor (0x007A43A0 / 0x007A54A0): default-constructed intelligent
// pointers store only their vtable, the effect pointers are constructed from 0 (SetPItem); the def name is block-scoped.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "engine/EHeroAbility.h"   // NF34: ?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z (Ego_r + FableWin)
#include "fable_compiler.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CBaseObject;
class CTCBase;
class CPlayer;

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

class CSpecialAbilitiesBattleChargeDef {
public:
    virtual void v00();
    long RefCount;                                  // +0x04
};

template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
};

class CDefinitionManager {
public:
    long GetGlobalIndexFromClassIndex(const CCharString& className, long classIndex) const;   // 0x009AD390
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;            // 0x007A90F0 for this def
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();                                     // 0x0044C6B0
};

struct CBaseIntelligentPointer {
    virtual ~CBaseIntelligentPointer();             // 0x00A01C10
    CThing* m_pItem;                                // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    void SetPItem(CBaseObject* item);               // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01238C6C
    CIntelligentPointer() : CBaseIntelligentPointer() {}
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;
    SEntry* last;
    SEntry* LowerBound(const ETCInterfaceType& type);           // 0x0040F020
    const SEntry* LowerBound(const ETCInterfaceType& type) const;     // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCInventoryAbilities {
public:
    long GetAbilityLevel(EHeroAbility ability) const;             // 0x005EDE93 (EHeroAbility)
};

// Respell (agentNF27, 2026-11-12, FAM10 NAME_FIXES): the callee 0x00487170 was bound as ?StopChargeMode@CPlayer@@QAEXXZ on a local CPlayer;
//   Ego_r.pdb and FableWin.pdb name it ?SpecialAbilityFreezeControls@CPlayer@@QAEXXZ (AddMode(PLAYER_MODE_SPECIAL_ABILITY_FREEZE_CONTROLS,
//   false), the last of the Unfreeze / Freeze / SpecialAbilityUnfreeze / SpecialAbilityFreeze block), declared in engine/CPlayer.h under
//   FABLE_RETAIL_PLAYER_FREEZECONTROLS; the shared CPlayer replaces the local model (its SetModeState stand-in was unused).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_FREEZECONTROLS
#include "engine/CPlayer.h"

class CThing {
public:
    unsigned char _pad00[0x10];
    unsigned char ThingType;                        // +0x10 (2 = creature)
    unsigned char _pad11[0x20 - 0x11];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    CPlayer& GetPlayer();                     // 0x004C7A30
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::SEntry* it = map->LowerBound(key);
        CInterfaceMap::SEntry* end = map->last;
        return (it == end || type < it->first ? end : it)->second;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::SEntry* it = map->LowerBound(key);
        CInterfaceMap::SEntry* end = map->last;
        return (it == end || type < it->first ? end : it)->second;
    }
};

struct CTCSpellCastState {                          // interface type 0xA7 (class not pinned)
    unsigned char _pad00[0x0c];
    bool Active;                                    // +0x0c
    unsigned char _pad0d[3];
    long Mode;                                      // +0x10
};

#include "engine/C3DVector.h"

template<class T> struct CVector {                  // retail STLport vector, 12 bytes
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    CVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

class CTCBattleCharge : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBattleCharge();
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
            // vtable 0x0126CBFC
public:
    CIntelligentPointer<CThing> PTarget;            // +0x0c
    CDefPointer<const CSpecialAbilitiesBattleChargeDef> PDef;   // +0x14
    C3DVector PositionStartedFrom;                  // +0x18
    CIntelligentPointer<CThing> CollidedThing;      // +0x24
    bool StartedMoving;                             // +0x2c
    bool JustReleased;                              // +0x2d
    bool DirectionOverride;                         // +0x2e
    unsigned char _pad2f;
    C3DVector DirectionOverrideVector;              // +0x30
    float DashDistance;                             // +0x3c
    long SpellLevel;                                // +0x40
    CIntelligentPointer<CThing> PItemRemoved;       // +0x44
    float RadiusOfEffect;                           // +0x4c
    CIntelligentPointer<CThing> ShieldEffect;       // +0x50
    CIntelligentPointer<CThing> LeftFeetEffect;     // +0x58
    CIntelligentPointer<CThing> RightFeetEffect;    // +0x60
    long PoseDelay;                                 // +0x68
    bool StartPoseDelay;                            // +0x6c
    bool HitSomething;                              // +0x6d
    CVector<CIntelligentPointer<CThing> > PeopleHit;   // +0x70
    C3DVector DisplacementVector;                   // +0x7c
    bool IsZTargetting;                             // +0x88
    bool FakeCollideWithSomething;                  // +0x89
    long ChargeDelayFrameCount;                     // +0x8c
    bool CompletedExitModes;                        // +0x90
    CTCBattleCharge(CThing& parent);
    private:
    void Reset();
    public:
                                   // 0x007A6F00
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662650 ?FinishCurrentAction@CThingCreatureBase@@QAEXXZ (was ?FinishCurrentAction@CThing@@QAEXXZ)
class CThingCreatureBase { public: void FinishCurrentAction(); };
CTCBattleCharge::CTCBattleCharge(CThing& parent)
    : CTCBase(parent), DashDistance(0.0f), SpellLevel(0), RadiusOfEffect(0.0f), ShieldEffect(0), LeftFeetEffect(0),
      RightFeetEffect(0), PoseDelay(0), StartPoseDelay(false), HitSomething(false), DisplacementVector(0.0f, 0.0f, 0.0f),
      FakeCollideWithSomething(false), ChargeDelayFrameCount(0), CompletedExitModes(false)
{
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_BATTLE_CHARGE_DEF", -1);
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &PDef);
    if (ParentThing->ThingType == 2) {
        if (ParentThing->HasTC(0xa7)) {
            CTCSpellCastState* state = (CTCSpellCastState*)ParentThing->GetTC(0xa7);
            state->Active = true;
            state->Mode = 0xc;
        }
        ParentThing->GetPlayer().SpecialAbilityFreezeControls();
    }
    const CThing* parentThing = ParentThing;
    if (parentThing->HasTC(0x6f))
        SpellLevel = ((CTCInventoryAbilities*)parentThing->GetTC(0x6f))->GetAbilityLevel(HERO_ABILITY_BATTLE_CHARGE);
    Reset();
    reinterpret_cast<CThingCreatureBase*>(ParentThing)->FinishCurrentAction();
}