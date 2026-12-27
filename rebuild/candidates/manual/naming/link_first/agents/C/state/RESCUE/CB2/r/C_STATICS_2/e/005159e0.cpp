// std::set<signed char>: the destructor of the set -- frees all nodes and the header
// Leaf: ??1?$set@CU?$less@C@std@@V?$allocator@C@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005159E0, 66 bytes.
// Name: STLport 4.6; the set is the local variable of CWorldMap::GetSoundThemesUsedInCurrentRegion 0x004FE7F0. FableWin.pdb and Ego_d.pdb list ?GetSoundTheme@CGameMapCell@@QBECXZ (a signed char) and std::set<signed char>.
// Tree or set: 0x00514620 has the same bytes. 0x005159A0, directly in front of this function, returns with a plain `ret`: the constructor set().
// Model: the shared stlport/fable_map.h; the function is written out of line because its address is taken.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline destructor out of line; never called)
void DestroySet(std::set<signed char>* s) { s->~set(); }
void (*ReferenceDestroySet())(std::set<signed char>*) { return &DestroySet; }
}
