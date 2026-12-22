// public: void __thiscall std::_Rb_tree<enum EWorldMapNameGraphic, struct std::pair<enum EWorldMapNameGraphic const, unsigned long>, struct std::_Select1st<struct std::pair<enum EWorldMapNameGraphic con
// Leaf: ?clear@?$_Rb_tree@W4EWorldMapNameGraphic@@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@U?$_Select1st@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@U?$less@W4EWorldMapNameGraphic@@@3@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450F50; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x00462FE4 (public: class std::_Rb_tree<enum EWorldMapNameGraphic, struct std::pair<enum EWorldMapName) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Model: the caller 0x00462FE4's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0045180F binds this address as ?clear@list_T_0045180f@std@@QAEXXZ
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
enum EWorldMapNameGraphic;

#pragma optimize("s", on)
template void std::_Rb_tree<EWorldMapNameGraphic, std::pair<EWorldMapNameGraphic const, unsigned long>, std::_Select1st<std::pair<EWorldMapNameGraphic const, unsigned long> >, std::less<EWorldMapNameGraphic>, std::allocator<std::pair<EWorldMapNameGraphic const, unsigned long> > >::clear();
