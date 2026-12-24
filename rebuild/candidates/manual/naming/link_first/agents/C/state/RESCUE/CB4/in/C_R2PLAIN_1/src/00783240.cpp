// CTCBoastingCrowdControl::OnKillCrowd(CThing& hero) -- forget the boasting crowd recorded for this hero: find the hero's UID in the hero -> crowd-thing map and erase that entry
// Leaf: ?OnKillCrowd@CTCBoastingCrowdControl@@QAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00783240, 99 bytes (+ int3 padding to 112), __fastcall `ret 4`.
// Identity: Ego_r.pdb `?OnKillCrowd@CTCBoastingCrowdControl@@QAEXAAVCThing@@@Z` (the only CTCBoastingCrowdControl member
//   taking just a CThing&); its caller 0x00784C7C fetches interface 0x73 (CTCBoastingCrowdControl) and passes a
//   GetPItem() thing. Same map and find as the landed CTCBoastingCrowdControl::GetCrowdGroup 0x00783730.
// Callees: map<unsigned __int64, CIntelligentPointer<CThing>>'s _M_find @ 0x00782E90 (node pointer in eax), STLport
//   `_Rb_global<bool>::_Rebalance_for_erase(z, root&, leftmost&, rightmost&)` @ 0x0042A34E (__cdecl), ~CBaseIntelligentPointer @ 0x00A01C10, free @ 0x00BFEA14.
// Layout: PDB CTCBoastingCrowdControl: Active +0x0c, HeroCrowdThings +0x10 (STLport map: header pointer, count);
//   node value pair<const unsigned __int64, CIntelligentPointer<CThing>> at +0x10 (key) / +0x18 (pointer); retail
//   CThing UniqueID +0x18.
// Shape: `it = HeroCrowdThings.find(hero.GetUID()); if (it != end()) HeroCrowdThings.erase(it);` -- the by-value UID
//   getter result is copied into the frame and its address passed to find; STLport's `erase(iterator)` is inlined:
//   rebalance with the header's parent/left/right addresses, destroy the node's value (only the intelligent pointer has
//   a destructor), `deallocate` = `if (p) free(p)`, then `--_M_node_count`.
extern "C" void __cdecl free(void* block);               // 0x00BFEA14

class CThing {
public:
    unsigned char    _pad00[0x18];
    unsigned __int64 UniqueID;                           // +0x18
    unsigned __int64 GetUID() const { return UniqueID; }
};

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

#define FABLE_RETAIL_STLP_TREE_MFIND_DECL   // _M_find 0x00782E90, declared only
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY   // _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, declared only
#include "stlport/fable_map.h"
typedef std::map<unsigned __int64, CIntelligentPointer<CThing> > CHeroCrowdMap;

class CTCBase {
public:
    virtual ~CTCBase();
    CThing* ParentThing;                                 // +0x04
    bool    ToBeRemoved;                                 // +0x08
    bool    IsInGlobalUpdateTCs;                         // +0x09
};

class CTCBoastingCrowdControl : public CTCBase {
public:
    bool          Active;                                // +0x0c
    CHeroCrowdMap HeroCrowdThings;                       // +0x10
    bool          CrowdSizesSuppressed;                  // +0x18

    void OnKillCrowd(CThing& hero);
};

void CTCBoastingCrowdControl::OnKillCrowd(CThing& hero)
{
    CHeroCrowdMap::iterator it = HeroCrowdThings.find(hero.GetUID());
    if (it != HeroCrowdThings.end())
        HeroCrowdThings.erase(it);
}
