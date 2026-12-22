// public: void __thiscall std::_Rb_tree<enum EClothingSuitPart, struct std::pair<enum EClothingSuitPart const, long>, struct std::_Select1st<struct std::pair<enum EClothingSuitPart const, long>>, struct
// Leaf: ?clear@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB795; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x004E54CC (public: class std::_Rb_tree<enum EClothingSuitPart, struct std::pair<enum EClothingSuitPar) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// Model: the caller 0x004E54CC's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at e3b1f7526e).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004DD159 binds this address as @helper_4db795@4
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >::clear();
