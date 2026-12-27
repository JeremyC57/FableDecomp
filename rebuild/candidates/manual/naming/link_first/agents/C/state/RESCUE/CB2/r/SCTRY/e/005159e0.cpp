// std::set<signed char>: ~set() -- frees all nodes, then the header node
// Leaf: ??1?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005159E0, 66 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Evidence: see 0x0099A020 for the order of the two equal functions.
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline destructor out of line; never called)
void DestroySet(std::set<signed char>* s) { s->~set(); }
void (*ReferenceDestroySet())(std::set<signed char>*) { return &DestroySet; }
}
