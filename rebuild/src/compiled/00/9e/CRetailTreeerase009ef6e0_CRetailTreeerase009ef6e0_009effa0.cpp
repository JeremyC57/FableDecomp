// std::map<CCharString, CCountedPointer<CConsoleInputBase> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x009EF6E0 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EFFA0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_5, ruling R-B1-2): map<CCharString, CCountedPointer<CConsoleInputBase> > (CConsole::RegisteredConsoleInputs, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x009EF6E0. Byte-identical twin
//   of 0x009EFF10 (the tree destructor). Order: this body directly follows map::map() 0x009EFF60 (agree_pdb), the container's constructor (VC7.1 emits a container's constructor and
//   destructor together); see 0x009EFF10 for the checks (descriptive_names.tsv line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase009ef6e0@@QAE@XZ over a local node model, shared with 0x009EFF10 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CConsoleInputBase;

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CCharString, CCountedPointer<CConsoleInputBase> >::~map();

