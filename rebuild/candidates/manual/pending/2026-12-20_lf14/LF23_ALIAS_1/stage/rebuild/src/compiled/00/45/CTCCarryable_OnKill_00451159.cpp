// public: void __thiscall std::_Rb_tree<enum EOpinionDeedType, struct std::pair<enum EOpinionDeedType const, bool>, struct std::_Select1st<struct std::pair<enum EOpinionDeedType const, bool>>, struct st
// Leaf: ?clear@?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00451159; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x0045E1AE (public: class std::_Rb_tree<enum EOpinionDeedType, struct std::pair<enum EOpinionDeedType ) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Model: the caller 0x0045E1AE's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004519C2 binds this address as ?CActiveFile_step@@YIXPAUCActiveFile@@@Z
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/EOpinionDeedType.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EOpinionDeedType, std::pair<EOpinionDeedType const, bool>, std::_Select1st<std::pair<EOpinionDeedType const, bool> >, std::less<EOpinionDeedType>, std::allocator<std::pair<EOpinionDeedType const, bool> > >::clear();
