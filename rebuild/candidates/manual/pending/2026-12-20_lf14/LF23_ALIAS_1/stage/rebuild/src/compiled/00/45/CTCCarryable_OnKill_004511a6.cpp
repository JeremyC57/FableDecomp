// public: void __thiscall std::_Rb_tree<enum EOpinionAttitudeType, struct std::pair<enum EOpinionAttitudeType const, bool>, struct std::_Select1st<struct std::pair<enum EOpinionAttitudeType const, bool>
// Leaf: ?clear@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004511A6; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x0045E694 (public: class std::_Rb_tree<enum EOpinionAttitudeType, struct std::pair<enum EOpinionAttit) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CTCCarryable_OnKill@@YIXPAUList@@@Z.
// Model: the caller 0x0045E694's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00451A03 binds this address as @CActiveFile_helper_004511a6@4
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool> >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<EOpinionAttitudeType const, bool> > >::clear();
