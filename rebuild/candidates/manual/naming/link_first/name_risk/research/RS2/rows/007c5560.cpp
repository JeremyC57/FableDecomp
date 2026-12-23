// CTCGhostSword::CTCGhostSword(CThing& parent) -- constructor: CTCBase, a null def pointer, empty minion / effect / fade-timer vectors, no spell level or removed item, not cancelled; load SPECIAL_ABILITIES_GHOST_SWORD_DEF, convert its fade-in seconds to frames and take the spell level from the owner's ability inventory
// Leaf: ??0CTCGhostSword
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
//
// Retail 0x007C5560, 256 bytes incl. padding (`ret 4`); vtable 0x0126E494. Ego_r.pdb `??0CTCGhostSword@@QAE@AAVCThing@@@Z`.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800; CBaseIntelligentPointer ctor/SetPItem @ 0x00A01B10/0x00A01B90
// (CIntelligentPointer<CThing> vtable 0x01238C6C); CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0;
// CGameDefinitionManager::Get @ 0x0044C6B0 (__fastcall, twice); CDefinitionManager::GetGlobalIndexFromClassIndex @ 0x009AD390;
// CDefinitionManager::GetDef<CSpecialAbilitiesGhostSwordDef> @ 0x007C6600 (label "GetDef<CThingPhysicalSwitchDef>" is
// propagated); _ftol2 @ 0x00BFEA70; CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (interface 0x6F,
// word 3 bit 15: `test ch,ch ; jns`); CTCInventoryAbilities::GetAbilityLevel(EHeroAbility) @ 0x005EDE93 (ability 0xF).
// Global CMainGameComponent::GetConstantFPS() (long) @ 0x01375550.
// Layout: Ego_r.pdb CTCGhostSword with retail 12-byte STLport vectors (PDB 16): PDef +0x0C, Minions +0x10, MinionEffects
// +0x1C, MinionAliveTimer +0x28 (not initialised), FadeInTimer +0x2C, CurFadeInTimer +0x30, SpellLevel +0x3C,
// PItemRemoved +0x40, CutSceneCancelled +0x48; the def's fade-in seconds at retail +0x4C.
// Shape: the landed CTCDrainLife ctor (0x007C30E0) family: init-list members after the vtable store (one ebx zero
// register), the def name a named CCharString in its own block homed in the dead `parent` slot like the lookup key; here the
// frame-count conversion precedes the ability lookup.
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
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

class CSpecialAbilitiesGhostSwordDef {
public:
    virtual void v00();
    long RefCount;                                  // +0x04
    unsigned char _pad08[0x4c - 0x08];
    float FadeInSecs;                               // +0x4C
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
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;            // 0x007C6600 for the ghost-sword def
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();                                     // 0x0044C6B0
};

struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    void SetPItem(CBaseObject* item);               // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};

template <class T> struct SRetailAllocProxy {       // STLport _STLP_alloc_proxy
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {           // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCInventoryAbilities {
public:
    long GetAbilityLevel(EHeroAbility ability) const;             // 0x005EDE93 (EHeroAbility)
};

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};


class CThingAICreature;
class CTCGhostSword : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGhostSword();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
              // vtable 0x0126E494
public:
    CDefPointer<const CSpecialAbilitiesGhostSwordDef> PDef;  // +0x0C
    CRetailVector< CIntelligentPointer<CThingAICreature> > Minions;   // +0x10
    CRetailVector< CIntelligentPointer<CThing> > MinionEffects;       // +0x1C
    long MinionAliveTimer;                          // +0x28
    long FadeInTimer;                               // +0x2C
    CRetailVector<long> CurFadeInTimer;             // +0x30
    long SpellLevel;                                // +0x3C
    CIntelligentPointer<CThing> PItemRemoved;       // +0x40
    bool CutSceneCancelled;                         // +0x48
    CTCGhostSword(CThing& parent);
};

CTCGhostSword::CTCGhostSword(CThing& parent)
    : CTCBase(parent), FadeInTimer(0), SpellLevel(0), PItemRemoved(0), CutSceneCancelled(false)
{
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_GHOST_SWORD_DEF", -1);
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &PDef);
    FadeInTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeInSecs);
    CTCInventoryAbilities* abilities;
    if (ParentThing->GetInterface(&abilities, 0x6f))
        SpellLevel = abilities->GetAbilityLevel(HERO_ABILITY_GHOST_SWORD_SPELL);
}