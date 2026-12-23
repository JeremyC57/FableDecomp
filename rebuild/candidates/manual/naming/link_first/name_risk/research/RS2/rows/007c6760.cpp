// CTCTurncoatSpell::CTCTurncoatSpell(CThing& owner) -- build the turncoat-spell component: its will-button helper timer for ability 5, def pointer, intelligent pointers and timers; mark the owner's ability-cast component as busy with ability 5, load SPECIAL_ABILITIES_TURNCOAT_SPELL_DEF, read the owner's turncoat ability level and turn the def's per-level duration tables into whole frames plus fractions
// Leaf: ??0CTCTurncoatSpell@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model (CTCBaseModel, which bound a made-up constructor name to
//   0x00686800) is gone; the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe @ 0x007C6760, 480 bytes (`ret 4`, no EH frame).
// Shape: the TC 0xA7 / 0x6F lookups are an inline HasTC (masked word) guarding an inline GetTC without its own bit test (const LowerBound for 0x6F); the def name is passed as `const char*` (built before the `push 1`); the frame/fraction pairs go through a named `whole` local.
// Callees: CTCBase ctor 0x00686800, CWillButtonHelperTimer ctor 0x008EDFF0, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90,
//   LowerBound 0x0040F020 / 0x004365B0 (const), CCharString ctor/dtor 0x0099EBF0/0x0099EAE0, definition manager 0x0044C6B0 (__fastcall),
//   GetGlobalIndexFromClassIndex 0x009AD390, GetDef<CTurncoatSpellDef> 0x007C7720, CTCInventoryAbilities::GetAbilityLevel 0x005EDE93, __ftol2
// Naming wave 17: the CWillButtonHelperTimer ctor is c672's (EHeroAbility, CThing&) one (??0CWillButtonHelperTimer@@QAE@W4EHeroAbility@@AAVCThing@@@Z);
//   the ability is a cast of the landed value (no enumerator ordinal source) -- name-only.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "engine/EHeroAbility.h"   // NF34: ?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z (Ego_r + FableWin)
#include "fable_compiler.h"
class CCharString; enum ETCInterfaceType;
class CTCBase;
class CThing;
class CCharString { public:
    void* m_data;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    virtual void v00();
    unsigned char _pad04[0x1c];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        return (it == map->end() || type < it->first ? map->end() : it)->second;
    }
    FABLE_FORCEINLINE CTCBase* GetTCC(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(key);
        return (it == map->end() || type < it->first ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE void GetInterface(long interfaceType, T** out)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType key = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            *out = (T*)(it == map->end() || interfaceType < it->first ? map->end() : it)->second;
        }
    }
    template<class T> FABLE_FORCEINLINE void GetInterfaceC(long interfaceType, T** out) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType key = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(key);
            *out = (T*)(it == map->end() || interfaceType < it->first ? map->end() : it)->second;
        }
    }
};
// (NF34: the local empty EHeroAbility enum is replaced by engine/EHeroAbility.h, included above)
struct CWillButtonHelperTimer {
    unsigned char _pad[0x34];
    CWillButtonHelperTimer(EHeroAbility ability, CThing& owner);   // 0x008EDFF0
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CThingIntelligentPointer : CBaseIntelligentPointer {         // vtable 0x0123E7D8
    CThingIntelligentPointer() { }
};
struct CCreatureIntelligentPointer : CBaseIntelligentPointer {      // vtable 0x01238C6C
    CCreatureIntelligentPointer() { }
    CCreatureIntelligentPointer(CBaseObject* item) { SetPItem(item); }
};
struct CFloatVector { float* First; float* Last; float* EndOfStorage; };
struct CTurncoatSpellDef {
    unsigned char _pad00[0x3c];
    CFloatVector DurationSeconds;                       // +0x3c
    CFloatVector ChargeSeconds;                         // +0x48
    unsigned char _pad54[0x6c - 0x54];
    CFloatVector CooldownSeconds;                       // +0x6c
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CDefinitionManager { public:
    long GetGlobalIndexFromClassIndex(const CCharString& name, long classIndex) const;   // 0x009AD390 (NF34: Ego_r + FableWin)
    bool GetDef(long index, CDefPointer<CTurncoatSpellDef>* def);     // 0x007C7720
};
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };  // 0x0044C6B0
struct CTCAbilityCast { unsigned char _pad[0x0c]; bool Busy; unsigned char _pad0d[3]; long Ability; };
class CTCInventoryAbilities { public: long GetAbilityLevel(EHeroAbility ability) const; };   // 0x005EDE93
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CTCTurncoatSpell : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCTurncoatSpell();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
 public:
    CWillButtonHelperTimer Timer;                       // +0x0c
    CDefPointer<CTurncoatSpellDef> Def;                 // +0x40
    CThingIntelligentPointer Target;                    // +0x44
    long Level;                                         // +0x4c
    long State;                                         // +0x50
    CCreatureIntelligentPointer Caster;                 // +0x54
    float DurationFraction;                             // +0x5c
    long Counter;                                       // +0x60
    long DurationFrames;                                // +0x64
    float ChargeFraction;                               // +0x68
    long Counter2;                                      // +0x6c
    long ChargeFrames;                                  // +0x70
    CCreatureIntelligentPointer Creature1;              // +0x74
    CCreatureIntelligentPointer Creature2;              // +0x7c
    CCreatureIntelligentPointer Creature3;              // +0x84
    bool Active;                                        // +0x8c
    long CooldownLeft;                                  // +0x90
    long Cooldown;                                      // +0x94
    CTCTurncoatSpell(CThing& owner);
};

CTCTurncoatSpell::CTCTurncoatSpell(CThing& owner)
    : CTCBase(owner), Timer((EHeroAbility)5, *ParentThing), Level(0), State(0), Caster(0), Counter(0), Counter2(0),
      Creature3(0), Active(false), CooldownLeft(0), Cooldown(0)
{
    if (ParentThing->HasTC(0xa7)) {
        CTCAbilityCast* cast = (CTCAbilityCast*)ParentThing->GetTC(0xa7);
        cast->Busy = true;
        cast->Ability = 5;
    }
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_TURNCOAT_SPELL_DEF", 1);
    CGameDefinitionManager::Get().GetDef(index, &Def);
    if (ParentThing->HasTC(0x6f))
        Level = ((CTCInventoryAbilities*)ParentThing->GetTCC(0x6f))->GetAbilityLevel(HERO_ABILITY_TURNCOAT_SPELL);
    CTurncoatSpellDef* def = Def.Object;
    float duration = def->DurationSeconds.First[Level] / (float)CMainGameComponent::GetConstantFPS();
    long whole = (long)duration;
    DurationFrames = whole;
    DurationFraction = duration - (float)whole;
    float charge = def->ChargeSeconds.First[Level] / (float)CMainGameComponent::GetConstantFPS();
    whole = (long)charge;
    ChargeFrames = whole;
    ChargeFraction = charge - (float)whole;
    long cooldown = (long)((float)CMainGameComponent::GetConstantFPS() * def->CooldownSeconds.First[Level]);
    Cooldown = cooldown;
    CooldownLeft = cooldown;
}