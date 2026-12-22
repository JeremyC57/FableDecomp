// public: void __thiscall std::_Rb_tree<long, struct std::pair<long const, float>, struct std::_Select1st<struct std::pair<long const, float>>, struct std::less<long>, class std::allocator<struct std::p
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJM@std@@U?$_Select1st@U?$pair@$$CBJM@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJM@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DBAD3; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x004E4EEC (public: class std::_Rb_tree<long, struct std::pair<long const, float>, struct std::_Select) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// Model: the caller 0x004E4EEC's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at e3b1f7526e).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004DD42F binds this address as ?Helper_4dbad3@@YIXPAUCActiveFile@@@Z
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"

#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, float>, std::_Select1st<std::pair<long const, float> >, std::less<long>, std::allocator<std::pair<long const, float> > >::clear();
