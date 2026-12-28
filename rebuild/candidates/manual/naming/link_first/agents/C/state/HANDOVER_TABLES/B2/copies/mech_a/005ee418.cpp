// CTCInventoryAbilities::FrameUpdate() -- once the inventory is closed and nothing blocks it, gives the pending abilities tutorial through the hero component
// Leaf: ?FrameUpdate@CTCInventoryAbilities@@UAEXXZ
// Respell (agent DEF38, 2026-12-07, R37-1): the self is the Ego_r.pdb + FableWin.pdb ?FrameUpdate@CTCInventoryAbilities@@UAEXXZ, the
//   CTCBase slot-9 override that the CTCInventoryAbilities ctor's vftable 0x01256AD4 emits (was the non-virtual QAE stand-in). Narrow
//   port (R37-2: the row-local CThing / CWorld / CTCHero / CPlayerGui models fail strict headers at HEAD and still do): CTCBase declares
//   the virtual, so its vfptr replaces the explicit __vftable word at +0x00; no other change.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the interface lookup written as the ternary entry pick (`((it == last || type < it->type) ? last : it)->component`, the landed 0x00584157 idiom): the component loads straight into ecx
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EE418, 130 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`).
// Callees: CTCBase::PeekWorld() @ 0x00686A80 (+0xA4 Paused), std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound
//          @ 0x0040F020, CTCHero::GiveTutorialForCategory(ETutorialCategory, bool) @ 0x006C9FA0 (result dropped).
// Globals: the player GUI @ 0x013B8790 (+0xFD, an unidentified blocking flag).
// Shape: four nested early-outs (pending flag, InventoryOpen, the GUI flag, the world's Paused byte); the parent's
// presence test plus a `__forceinline` GetTCUnchecked<CTCHero>(0x29) returning the component (loaded straight into
// ecx; the out-pointer GetInterface form goes through eax), key in the `push ecx` frame word, null-tested;
// the pending flag is cleared whenever the checks pass.
// Layout: retail CTCInventoryAbilities WaitingToGiveTutorial +0x140 (PDB +0x158); CTCInventoryBase InventoryOpen
// +0x58 (PDB +0x60); CWorld Paused +0xA4.
#include "fable_compiler.h"
#pragma optimize("s", on)

class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad_0x00[0x20];
    std::bitset<274> m_present;                         // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    bool HasTC(long wanted) { return m_present.test(wanted); }
    template<class T> FABLE_FORCEINLINE T* GetTCUnchecked(long wanted)
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
};

#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26   // NF315: the shared ETutorialCategory enum (Ego_d TPI 0xCE58) for the PDB parameter type
#include "engine/ETutorialCategory.h"
class CTCHero { public:                                     // interface type 0x29
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0 (NF315: ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z, Ego_r + FableWin)
};

class CWorld { public:
    unsigned char _pad_0x00[0xA4];
    bool          Paused;                            // +0xA4
};

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    unsigned char _pad_0x00[0xFD];
    bool          BlockingTutorials;                 // +0xFD
};


class CTCBase
{
public:
    virtual void FrameUpdate();        // CTCBase slot 9 (vfptr +0x00)
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};
namespace NInventory {
class CTCInventoryBase : public CTCBase
{
public:
};
}

class CTCInventoryAbilities : public NInventory::CTCInventoryBase { public:
    CThing*       ParentThing;                       // +0x04 CTCBase (after CTCBase's vfptr)
    unsigned char _pad_0x08[0x50];
    bool          InventoryOpen;                     // +0x58 (CTCInventoryBase)
    unsigned char _pad_0x59[0xE7];
    bool          WaitingToGiveTutorial;             // +0x140

    virtual void FrameUpdate();
};

void CTCInventoryAbilities::FrameUpdate()
{
    if (WaitingToGiveTutorial && !InventoryOpen && !CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().BlockingTutorials && !PeekWorld().Paused) {
        CThing* thing = ParentThing;
        if (thing->HasTC(0x29)) {
            CTCHero* hero = thing->GetTCUnchecked<CTCHero>(0x29);
            if (hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_ABILITY_CYCLING, false);
        }
        WaitingToGiveTutorial = false;
    }
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
