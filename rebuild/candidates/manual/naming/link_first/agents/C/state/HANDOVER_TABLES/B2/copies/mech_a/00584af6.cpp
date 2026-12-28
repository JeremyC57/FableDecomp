// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Leaf: ?ClosePCScoreboard@CTCInventory@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
#pragma optimize("s", on)
// CTCInventory::ClosePCScoreboard() -- closes the owner's PC scoreboard component (interface type 0x10D)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00584AF6, length 76 bytes; size-optimised TU with a frame pointer
// (`optimize("y",off)` + `("s",on)`, `leave`).
// Callees: std::bitset::test 0x00410DE0 on the thing's interface-presence bits (+0x20), CVectorMap::LowerBound
//          0x0040F020 on its sorted {type, component} map (+0x44), then the component's close routine 0x00562E70
//          (non-virtual; manifest label "~CParticleEffect" is propagated -- the body clears and releases the
//          member at +0x0c; its other caller is 0x00587900).
// Ego_r PDB: ?ClosePCScoreboard@CTCInventory@@QAEXXZ.
// The lookup is the thing's inlined GetInterface template (the landed out-of-line copies, e.g. 0x007BEA08, have
// the same bitset-then-lower-bound shape with a by-address key in the frame slot).
// Retail layout: CTCBase ParentThing at +0x04 (the PDB header layout of CTCInventory is wider), so `this` is
// modelled locally; the scoreboard class and its close routine are named by use.
// Shape: the result of GetInterface is ignored and the close is called unconditionally: when the interface is
// absent the out variable is never written, and VC7.1 gave it the same frame slot as the lookup key (`mov eax,
// [ebp-4]` on the absent path). 0x10D does not fit a byte immediate, so it lives in edi for the push, the key
// store and the compare. A size TU only inlines the lookup when it is `__forceinline`.
class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

// NF70 (round 7, land1117fu q10739): the CTCPCScoreboard stand-in is CTCHeroOnlineScoreboard (engine/CTCHeroOnlineScoreboard.h, NF62's
//   FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLOSE): the Ego_r.pdb / FableWin.pdb ?Close@CTCHeroOnlineScoreboard@@QAEXXZ 0x00562E70.
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLOSE
#include "engine/CTCHeroOnlineScoreboard.h"

class CTCInventory { public:
    virtual void v00();
    CThing* ParentThing;                             // +0x04
    void ClosePCScoreboard();
};

void CTCInventory::ClosePCScoreboard()
{
    CTCHeroOnlineScoreboard* scoreboard;
    ParentThing->GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->Close();
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
