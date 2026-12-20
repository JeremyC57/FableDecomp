// std::set<CThing*>::~set() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x0079EEC0 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$set@PAVCThing@@U?$less@PAVCThing@@@std@@V?$allocator@PAVCThing@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F450, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF16, R-B1-2 form): set<CThing*> (Ego_r CTCPhysicalShieldSpell::AllowReactionAttackers), whose tree's _M_erase is 0x0079EEC0; the spelling is in
//   FableWin.pdb (one PDB name set). Twin of 0x0079F2E0 (the tree destructor). Order: this body directly follows set::set() 0x0079F410 (agree_pdb).
// Form: the existing opt-in FABLE_RETAIL_SPEECH_SET_DTOR26 gives std::set its empty out-of-line destructor (landed form, B_RTREEDTOR_9); the
//   explicit instantiation emits the copy retail keeps.
// Was the stand-in ??1CRetailTree_erase0079eec0@@QAE@XZ over a local node model, shared with 0x0079F2E0 (group-1 collision).
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
class CThing;
#include "stlport/fable_map.h"

template std::set<CThing*>::~set();
