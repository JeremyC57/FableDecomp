// std::set<CDisplayModeDesc>::~set() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x009C1DC0 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$set@VCDisplayModeDesc@@U?$less@VCDisplayModeDesc@@@std@@V?$allocator@VCDisplayModeDesc@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C2B40, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_9, ruling R-B1-2): set<CDisplayModeDesc> (the display-mode set CDisplayManager::EnumerateDisplayModes 0x009C02D0 builds), whose tree's _M_erase is the proven callee 0x009C1DC0. Byte-identical twin
//   of 0x009C2630 (the tree destructor). Order: this body directly follows set::set() 0x009C2B00 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x009C2630 for the checks (descriptive_names.tsv line).
// Form: STLport's set has no user-declared destructor; the header's existing opt-in FABLE_RETAIL_SPEECH_SET_DTOR26 gives it the same empty
//   inline body (the member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase009c1dc0@@QAE@XZ over a local node model, shared with 0x009C2630 (group-1 collision).
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CDisplayModeDesc.h"

template std::set<CDisplayModeDesc>::~set();

