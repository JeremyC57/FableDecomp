// std::set<NUISystem::CComponent*>::~set() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00534C60 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$set@PAVCComponent@NUISystem@@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@PAVCComponent@NUISystem@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00535790, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): set<NUISystem::CComponent*> (NUISystem::CComponent::PositionChildren, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00534C60; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x00535650 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows set::set() 0x00535750 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x00535650 for the checks.
// Form: the existing opt-in FABLE_RETAIL_SPEECH_SET_DTOR26 gives std::set its empty out-of-line destructor (landed form, B_RTREEDTOR_9); the
//   explicit instantiation emits the copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00534c60@@QAE@XZ over a local node model, shared with 0x00535650 (group-1 collision).
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }

template std::set<NUISystem::CComponent*>::~set();
