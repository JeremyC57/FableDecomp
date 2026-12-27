// std::set<char>: set() -- an empty set
// Leaf: ??0?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A0B0, 54 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline constructor out of line; never called)
std::set<char>* ConstructSet(void* p) { return new (p) std::set<char>; }
std::set<char>* (*ReferenceConstructSet())(void*) { return &ConstructSet; }
}
