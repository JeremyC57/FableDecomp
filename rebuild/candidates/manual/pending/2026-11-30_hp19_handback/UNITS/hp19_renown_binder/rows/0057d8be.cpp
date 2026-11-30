// CTCHeroStats::AddRenown(long) -- adds renown, levels up while the current level is paid for, and shows the change overhead and in the player GUI
// Leaf: ?AddRenown@CTCHeroStats@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057D8BE, 210 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`).
// Callees: CTCHeroStats::GetPercentageThroughRenownLevel() const @ 0x0057AAD9 (landed), CTCBase::
//          GetDefinitionManager() @ 0x006869D0 (+0xDC its CHeroStatsDef; RenownLevelCosts at def +0xAC),
//          CTCHeroStats::UpgradeRenownLevel() @ 0x0057CAE9, std::bitset::test @ 0x00410DE0, CVectorMap<
//          ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020, the overhead display's renown entry (interface 0xB7)
//          @ 0x007B7CD0 (manifest "CTCMarketPlace_AddRenownEntry"; the class is the one built by the CTCOverheadDisplay
//          ctor 0x007B7BC0 next to it), and the player GUI's renown-change setter @ 0x00437920 (stores the value in
//          the sub-object at +0x1A8; manifest "AddMoralityChange" is propagated) through (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) @ 0x013B8790.
// Shape: both counters are floored at 0 through the `long&` ClampMin helper (`cmp [m],0 ; jge ; and [m],0`); the
// level-up loop is `while (GetPercentageThroughRenownLevel() >= 1.0f)` (`test ah,1 ; jne` exit, rotated), the
// carried-over points computed before UpgradeRenownLevel and stored after it. The overhead entry uses the CHECKED
// out-parameter GetInterface (the absent arm skips to the GUI call).
// Layout: retail CTCHeroStats sits 8 bytes below the PDB: RenownLevel +0x70, RenownPointsInLevel +0x78,
// RenownTotal +0x7C.
// HP19 (2026-11-30, RHP18-4 / R502-2): CVectorMap.h is included before the size pragmas with the landed opt-in
//   FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26 (as 0x005CD4C4 / 0x00832260 do): the explicit
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound instance keeps the genuine generic body in the default (speed) mode, so the
//   pick-any copy the forced-inline GetTC calls is retail 0x0040F020's body instead of a frame-pointer size-mode copy (a template
//   instance takes the TU's mode at its end).
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "engine/CVectorMap.h"

#pragma optimize("y", off)
#pragma optimize("s", on)

class CTCBase;

static inline void ClampMin(long& value, long minimum)
{
    if (value < minimum)
        value = minimum;
}

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CLongVector {                                 // retail std::vector<long>: first, last, end
    long* m_pFirst;
    long* m_pLast;
    long* m_pEnd;
    const long& operator[](unsigned long index) const { return m_pFirst[index]; }
};

class CHeroStatsDef { public:
    unsigned char _pad_0x00[0xAC];
    CLongVector   RenownLevelCosts;                  // +0xAC (PDB +0xB4)
};

class CGameDefinitionManager { public:
    unsigned char  _pad_0x00[0xDC];
    CHeroStatsDef* PHeroStatsDef;                    // +0xDC
};

class CTCOverheadDisplay { public:
    void AddRenownChange(float renown);               // 0x007B7CD0; NF296: PDB name, was AddRenownEntry
};

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void AddRenownChange(long change);               // 0x00437920 Ego_r / FableWin ?AddRenownChange@CPlayerGui@@QAEXJ@Z (HP18: was the stand-in SetRenownChange_00437920)
};

class CTCBase
{
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

class CTCHeroStats : public CTCBase { public:
    void*         __vftable;                         // +0x00
    CThing*       ParentThing;                       // +0x04 CTCBase
    unsigned char _pad_0x08[0x68];
    long          RenownLevel;                       // +0x70 (PDB +0x78)
    long          RenownMaxLevel;                    // +0x74 (PDB +0x7C)
    long          RenownPointsInLevel;               // +0x78 (PDB +0x80)
    long          RenownTotal;                       // +0x7C (PDB +0x84)

    float GetPercentageThroughRenownLevel() const;   // 0x0057AAD9
    void UpgradeRenownLevel();                       // 0x0057CAE9
    void AddRenown(long renown);
};

void CTCHeroStats::AddRenown(long renown)
{
    RenownPointsInLevel += renown;
    ClampMin(RenownPointsInLevel, 0);
    RenownTotal += renown;
    ClampMin(RenownTotal, 0);
    while (GetPercentageThroughRenownLevel() >= 1.0f) {
        const CHeroStatsDef* def = GetDefinitionManager().PHeroStatsDef;
        long carried = RenownPointsInLevel - def->RenownLevelCosts.m_pFirst[RenownLevel];
        UpgradeRenownLevel();
        RenownPointsInLevel = carried;
    }
    if (renown != 0) {
        CTCOverheadDisplay* display;
        if (ParentThing->GetTC(TCI_OVERHEAD_DISPLAY, &display))
            display->AddRenownChange((float)renown);
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().AddRenownChange(renown);
    }
}