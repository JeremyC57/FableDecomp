// public: void __thiscall std::_Rb_tree<enum EQuakeLength, struct std::pair<enum EQuakeLength const, float>, struct std::_Select1st<struct std::pair<enum EQuakeLength const, float>>, struct std::less<en
// Leaf: ?clear@?$_Rb_tree@W4EQuakeLength@@U?$pair@$$CBW4EQuakeLength@@M@std@@U?$_Select1st@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@U?$less@W4EQuakeLength@@@3@V?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DBCD4; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x004E6645 (public: class std::_Rb_tree<enum EQuakeLength, struct std::pair<enum EQuakeLength const, f) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// Model: the caller 0x004E6645's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 90f6d1f654).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004DD5EE binds this address as ?clear@list_T_004dd5ee@std@@QAEXXZ
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/NCreatureActionEvents.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EQuakeLength, std::pair<EQuakeLength const, float>, std::_Select1st<std::pair<EQuakeLength const, float> >, std::less<EQuakeLength>, std::allocator<std::pair<EQuakeLength const, float> > >::clear();
