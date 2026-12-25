// CTCSummonSpell::CTCSummonSpell(CThing& parent) -- the summon-spell component: look up its SPECIAL_ABILITIES_SUMMON_SPELL_DEF, resolve the base summon creature's global def once (class static), start both fade-in timers from the def's fade-in time and take the caster's summon ability level
// Leaf: ??0CTCSummonSpell
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079A6E0, 305 bytes, `ret 4`; vtable 0x0126C2B4.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CBaseIntelligentPointer ctor @ 0x00A01B10 (x2) / SetPItem @ 0x00A01B90,
//   CCharString(const char*, long) @ 0x0099EBF0 ("SPECIAL_ABILITIES_SUMMON_SPELL_DEF" @ 0x01235C3C), CGameDefinitionManager::Get()
//   @ 0x0044C6B0 (`__fastcall`, three times), CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long) const
//   @ 0x009AD390, ~CCharString @ 0x0099EAE0 (x2), CDefinitionManager::GetDef<CSpecialAbilitiesSummonSpellDef> @ 0x0079BD10,
//   CDefStringTable::GetString(long) @ 0x009D49B0 (on GDefStringTable @ 0x013CA828), CDefinitionManager::
//   GetDefGlobalIndexFromName(const CCharString&) @ 0x009AD410, __ftol2 @ 0x00BFEA70, the const interface LowerBound
//   @ 0x004365B0 (interface 0x6F), CTCInventoryAbilities::GetAbilityLevel(EHeroAbility) @ 0x005EDE93 (ability 10).
//   Globals: CTCSummonSpell::CurrentCreatureGlobalDefNum @ 0x0138306C (class static), CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Layout: Ego_r.pdb CTCSummonSpell (pack(1): Minion at the odd +0x11, CIntelligentPointer<CThingAICreature> vtable
//   0x0123E7E0): PDef +0x0C, JustReleased +0x10, FadeInTimer +0x1C, CurFadeInTimer +0x20, SpellLevel +0x24, CurTimer +0x28,
//   PItemRemoved (CIntelligentPointer<CThing>, vtable 0x01238C6C) +0x2C, CutSceneCancelled +0x34; CSpecialAbilitiesSummonSpellDef
//   BaseSummonCreatureName +0x48, FadeInTime +0x4C (PDB -8: the def's 12-byte vector).
// Shape: the landed CTCForcePushPower ctor (0x007A54A0): init-list members after the vtable store sharing the ebx zero; the
//   class-name string in its own block; the creature-name string a block-scoped by-value result; `FadeInTimer =
//   CurFadeInTimer = ...` stores CurFadeInTimer first.
// agentNF187 (q6323): the class static at 0x0138306C respelled in place to Ego_r / FableWin S_PUB32 ?CurrentCreatureGlobalDefNum@CTCSummonSpell@@0JA
//   (private LF_STMEMBER of CTCSummonSpell; the persist key "CurrentCreatureGlobalDefNum" of 0x0072AB40 agrees); was the made-up public SummonCreatureGlobalDefNum.
// TU: the destructor 0x0079A620 is in the same file. Only then the deleting destructor 0x0079BDF0 beside the class table takes it in line, as Fable.exe has it.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/EHeroAbility.h"   // NF34: ?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z (Ego_r + FableWin)
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CBaseObject;
class CTCBase;
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length);         // 0x0099EBF0
    CCharString(const CCharString& other);
    ~CCharString();                                     // 0x0099EAE0
};
class CDefStringTable {
public:
    CCharString GetString(long) const;   // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                // 0x013CA828
class CSpecialAbilitiesSummonSpellDef {
public:
    virtual void v00();
    long RefCount;                                      // +0x04
    unsigned char _pad08[0x48 - 0x08];
    long  BaseSummonCreatureName;                       // +0x48 CDefString
    float FadeInTime;                                   // +0x4c
};
template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    T* operator->() const { return Object; }
};
class CDefinitionManager {
public:
    long GetGlobalIndexFromClassIndex(const CCharString& className, long classIndex) const;   // 0x009AD390
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;   // 0x0079BD10 for the summon-spell def
public:
    long GetDefGlobalIndexFromName(const CCharString&) const;   // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();   // 0x0044C6B0
};
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                    // +0x04
    CBaseIntelligentPointer();                          // 0x00A01B10
    void SetPItem(CBaseObject* item);                   // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();
    CIntelligentPointer() : CBaseIntelligentPointer() {}
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};
class CThingAICreature;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;
    SEntry* last;
    const SEntry* LowerBound(const ETCInterfaceType& type) const;         // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCInventoryAbilities {
public:
    long GetAbilityLevel(EHeroAbility ability) const;                 // 0x005EDE93 (EHeroAbility)
};
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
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
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
#pragma pack(push, 1)
class CTCSummonSpell : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCSummonSpell();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
                 // vtable 0x0126C2B4
public:
    CDefPointer<const CSpecialAbilitiesSummonSpellDef> PDef;   // +0x0c
    bool JustReleased;                                  // +0x10
    CIntelligentPointer<CThingAICreature> Minion;       // +0x11
    unsigned char _pad19[3];
    long FadeInTimer;                                   // +0x1c
    long CurFadeInTimer;                                // +0x20
    long SpellLevel;                                    // +0x24
    long CurTimer;                                      // +0x28
    CIntelligentPointer<CThing> PItemRemoved;           // +0x2c
    bool CutSceneCancelled;                             // +0x34
private:
    static long CurrentCreatureGlobalDefNum;   // 0x0138306C ?CurrentCreatureGlobalDefNum@CTCSummonSpell@@0JA (Ego_r + FableWin S_PUB32; private LF_STMEMBER)
public:
    CTCSummonSpell(CThing& parent);
};
#pragma pack(pop)

CTCSummonSpell::CTCSummonSpell(CThing& parent)
    : CTCBase(parent), JustReleased(true), FadeInTimer(0), CurFadeInTimer(0), SpellLevel(0), CurTimer(0),
      PItemRemoved(0), CutSceneCancelled(false)
{
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_SUMMON_SPELL_DEF", -1);
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &PDef);
    if (CurrentCreatureGlobalDefNum == -1) {
        CCharString creatureName = GDefStringTable.GetString(PDef->BaseSummonCreatureName);
        CurrentCreatureGlobalDefNum = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(creatureName);
    }
    FadeInTimer = CurFadeInTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeInTime);
    if (ParentThing->HasTC(0x6f))
        SpellLevel = ((CTCInventoryAbilities*)ParentThing->GetTC(0x6f))->GetAbilityLevel(HERO_ABILITY_SUMMON_SPELL);
}

#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
class CCharString; enum ETCInterfaceType;

class CThingAICreature;
class CSpecialAbilitiesSummonSpellDef;

class CTCSummonSpell : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCSummonSpell();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();

public:
    CTCSummonSpell(CThing&);
    CDefPointer<const CSpecialAbilitiesSummonSpellDef> PDef;              // +0x0c
    bool                                     JustReleased;                 // +0x10
    CIntelligentPointer<CThingAICreature>    Minion;                       // +0x11
    long                                     FadeInTimer;                  // +0x1c
    long                                     CurFadeInTimer;               // +0x20
    long                                     SpellLevel;                   // +0x24
    long                                     CurTimer;                     // +0x28
    CIntelligentPointer<CThing>              PItemRemoved;                 // +0x2c
    bool                                     CutSceneCancelled;            // +0x34
};
FABLE_STATIC_ASSERT(offsetof(CTCSummonSpell, Minion) == 0x11);
FABLE_STATIC_ASSERT(offsetof(CTCSummonSpell, PItemRemoved) == 0x2c);

CTCSummonSpell::~CTCSummonSpell()
{
}
