// public: __thiscall std::_List_base<enum EGameAction, class std::allocator<enum EGameAction>>::~_List_base<enum EGameAction, class std::allocator<enum EGameAction>>(void)
// Leaf: ??1?$_List_base@W4EGameAction@@V?$allocator@W4EGameAction@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558AA0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x00558660 (NUISystem::CKeyRedefiner::~CKeyRedefiner) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// Model: the caller 0x00558660's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 90f6d1f654).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00558B00 binds this address as _ForwardTarget_00558aa0
//   0x00558B30 binds this address as ??1CKeyList_00558b30@NUISystem@@QAE@XZ
#include "engine/NUISystem_CKeyRedefiner.h"

template  std::_List_base<EGameAction, std::allocator<EGameAction> >::~_List_base<EGameAction, std::allocator<EGameAction> >();
