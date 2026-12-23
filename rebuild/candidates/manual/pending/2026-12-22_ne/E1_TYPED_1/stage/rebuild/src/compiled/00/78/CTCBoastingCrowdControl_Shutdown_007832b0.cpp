// CTCBoastingCrowdControl::Shutdown() -- kill every live crowd thing recorded in the hero -> crowd map, clear the map and mark the control inactive
// Leaf: ?Shutdown@CTCBoastingCrowdControl@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007832B0, 196 bytes (+ int3 padding to 208), __fastcall, plain `ret`.
// Identity: Ego_r.pdb `?Shutdown@CTCBoastingCrowdControl@@QAEXXZ`; vtable 0x0126B3AC slots 2 and 14 are `jmp` stubs to it
//   and OnSetInLimbo(true) (landed 0x00783A10) calls it (that source calls it KillAllCrowdThings).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3: the alive test reads it twice), CThing::Kill(bool) @
//   0x004C9B80, std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CIntelligentPointer<CThing> >, ..>::_M_erase @ 0x00782FE0.
// Layout: PDB CTCBoastingCrowdControl: Active +0x0c, HeroCrowdThings +0x10 (STLport map<unsigned __int64,
//   CIntelligentPointer<CThing>>: header pointer, node count); node value at +0x10 (key) / +0x18 (pointer); retail
//   CThing Dead = bit 0 of +0x91.
// Shape: `for (it = begin(); it != end; ++it) if (IS_THING_ALIVE(it->second.GetPItem())) it->second.GetPItem()->
//   Kill(true);` with end() in a local (ebx) and `++it` the inlined `_Rb_global<bool>::_M_increment`; `this` is parked
//   in the `push ecx` frame word while edi holds the node's pointer member; then STLport `clear()` inlined (`if
//   (_M_node_count != 0) { _M_erase(root); leftmost = header; root = 0; rightmost = header; _M_node_count = 0; }`) and
//   `Active = false`.
// Label correction: catalogued as `LTextTree_KillAllThings`; the body is CTCBoastingCrowdControl::Shutdown.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the standalone copy as its home 0x004292C0
#include "engine/CThing.h"
#include "engine/CTCBoastingCrowdControl.h"

#define IS_THING_ALIVE(t) ((t) && !(t)->IsDead())

typedef std::map<unsigned __int64, CIntelligentPointer<CThing>, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > > > CHeroCrowdMap;

void CTCBoastingCrowdControl::Shutdown()
{
    CHeroCrowdMap::iterator end = HeroCrowdThings.end();
    for (CHeroCrowdMap::iterator it = HeroCrowdThings.begin(); it != end; ++it) {
        if (IS_THING_ALIVE((*it).second.Get()))
            (*it).second.Get()->Kill(true);
    }
    HeroCrowdThings.clear();
    Active = false;
}
