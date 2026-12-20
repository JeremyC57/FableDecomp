// std::set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*>::~set() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00882BC0 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$set@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884220, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*> (the CScreenEffectPriorityStack key sets, erased by the landed Clear 0x00881210 and ~CScreenEffectPriorityStack 0x008814C0, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00882BC0; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x00883D60 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows set::set() 0x008841E0 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x00883D60 for the checks.
// Form: the existing opt-in FABLE_RETAIL_SPEECH_SET_DTOR26 gives std::set its empty out-of-line destructor (landed form, B_RTREEDTOR_9); the
//   explicit instantiation emits the copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00882bc0@@QAE@XZ over a local node model, shared with 0x00883D60 (group-1 collision).
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#include "stlport/fable_map.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

template std::set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*>::~set();
