// CCreatureAction_SummonerLightningOrbOutOfGroundSmash::PerformAction() -- remove creature mode 0x5a through the owner's mode manager when it has one, spawn THING_EXPLOSION_SUMMONER_LIGHTNING_GROUND_SMASH at the summoner and tell the explosion's driver to spare the summoner
// Leaf: ?PerformAction@CCreatureAction_SummonerLightningOrbOutOfGroundSmash@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CB500, length 189 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 =
// CTCCreatureModeManager, bit 17 of +0x24), CTCCreatureModeManager::RemoveMode(unsigned long) @ 0x0073ABA0,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CGameDefinitionManager::Get @ 0x0044C6B0 (static __fastcall),
// CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, CCharString::~CCharString @ 0x0099EAE0, CThing::GetPos
// @ 0x004C73D0, CreateThing(long, const C3DVector&) @ 0x0080C460 (`__fastcall`), the explosion driver's exclusion add
// @ 0x0080CBF0.
// Shape: the landed CCreatureAction_ScorpionTailPlunge::PerformAction (0x008C4810) without the explosion null test,
// preceded by the CHECKED out-parameter mode-manager lookup (component left in eax, `mov ecx,eax`); the lookup key,
// the def-name string and the unchecked driver out pointer share the one `push ecx` frame word.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CThing;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCCreatureModeManager { public:
    void RemoveMode(unsigned long mode);        // 0x0073ABA0
};
struct CExplosionDriver {
};
class CThing { public:
    unsigned char     _pad0[0x20];
    unsigned long     m_presentBits[9];     // +0x20 (byte +0x28 bit 1: the driver component is cached)
    CInterfaceMap     m_interfaces;         // +0x44
    unsigned char     _pad9[0x8];
    CExplosionDriver* m_pDriver;            // +0x5c
    const C3DVector& GetPos() const;   // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    bool GetTCDriver(CExplosionDriver** out)
    {
        if (m_presentBits[2] & 2) {             // the driver interface bit (byte +0x28 bit 1)
            *out = m_pDriver;
            return true;
        }
        return false;
    }
};
CThing* __fastcall CreateThing(long defIndex, const C3DVector& position);   // 0x0080C460

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length);   // 0x0099EBF0
    ~CCharString();                         // 0x0099EAE0
};
class CDefinitionManager { public:   // the PDB base the accessor belongs to (empty here: offset 0)
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410 (Ego_r.pdb CDefinitionManager, const)
};
class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();                 // 0x0044C6B0
};

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CCombatActionBase { public:                  // retail sizeof 0x114
    virtual void v00();
    unsigned char _pad04[4];                // +0x04
    CIntelligentPointer<CThing> PCreature;      // +0x08 CIntelligentPointer<CThingCreatureBase>
    unsigned char _pad10[0x114 - 0x10];     // +0x10
};
class CCreatureAction_SummonerLightningOrbOutOfGroundSmash : public CCombatActionBase { public:
    virtual void PerformAction();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z (was ?AddExcludedThing@CExplosionDriver@@QAEXPAVCThing@@@Z)
class CTCDExplosion { public: void SetThingAsImmune(CThing&); };
void CCreatureAction_SummonerLightningOrbOutOfGroundSmash::PerformAction()
{
    CTCCreatureModeManager* modeManager;
    if (PCreature.GetPItem()->GetInterface(&modeManager, 0x31))
        modeManager->RemoveMode(0x5a);
    long explosionIndex;
    {
        CCharString name("THING_EXPLOSION_SUMMONER_LIGHTNING_GROUND_SMASH", -1);
        explosionIndex = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    }
    CThing* explosion = CreateThing(explosionIndex, PCreature.GetPItem()->GetPos());
    CExplosionDriver* driver;
    explosion->GetTCDriver(&driver);
    reinterpret_cast<CTCDExplosion*>(driver)->SetThingAsImmune(*(PCreature.GetPItem()));
}