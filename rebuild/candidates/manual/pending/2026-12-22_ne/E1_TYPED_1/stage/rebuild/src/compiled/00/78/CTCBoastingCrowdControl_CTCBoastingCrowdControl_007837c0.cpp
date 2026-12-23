// CTCBoastingCrowdControl::CTCBoastingCrowdControl(CThing& thing) -- the boasting-crowd control component: an empty hero -> crowd-thing map, inactive, crowd sizes not suppressed
// Leaf: ??0CTCBoastingCrowdControl@@QAE@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007837C0, 112 bytes, __fastcall `ret 4`.
// Identity: the vtable it stores, 0x0126B3AC, is CTCBoastingCrowdControl (rtti-vtables.tsv); Ego_r.pdb
//   `??0CTCBoastingCrowdControl@@QAE@AAVCThing@@@Z`. The catalog's "CEngineSubPrimitive2DClockSprite_Constructor" is
//   propagated.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, malloc @ 0x00BFEA0E (the 0x20-byte tree header node),
//   std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CIntelligentPointer<CThing> >, ..>::_M_erase @ 0x00782FE0.
// Layout: PDB CTCBoastingCrowdControl with the retail 12-byte STLport map: Active +0x0c, HeroCrowdThings +0x10 (header
//   pointer, node count, empty comparator), CrowdSizesSuppressed +0x1c (PDB +0x20).
// Shape: the inlined STLport map constructor -- `_Rb_tree_base(allocator)`: header proxy zeroed, then `allocate(1)`
//   (malloc 0x20) stored; `_M_node_count(0)`; `_M_empty_initialize()` (red colour byte, root 0, leftmost = rightmost =
//   header, each re-reading the header word); the malloc's `add esp,4` lands after the member stores -- followed by the
//   body: `HeroCrowdThings.clear()` (the inlined STLport clear: `if (_M_node_count != 0) { _M_erase(root); ... }`) and
//   the two flag clears (body assignments: an initialiser for Active, declared before the map, would precede it).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL_DTOR_IMPLICIT   // compiler-generated in Ego_r, Ego_d and FableWin; retail expands it in 0x00784180
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CTCBoastingCrowdControl.h"

CTCBoastingCrowdControl::CTCBoastingCrowdControl(CThing& thing) : CTCBase(thing)
{
    HeroCrowdThings.clear();
    Active = false;
    CrowdSizesSuppressed = false;
}
