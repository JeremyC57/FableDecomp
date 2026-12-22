// public: __thiscall std::_Deque_base<class NUISystem::CComponent *, class std::allocator<class NUISystem::CComponent *>>::~_Deque_base<class NUISystem::CComponent *, class std::allocator<class NUISyste
// Leaf: ??1?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059AC77; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x005954AD (NUISystem::CFrontEndManager::~CFrontEndManager) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?FreeBuffer@CPointerArrayOwner_0059ac77@@QAEXXZ.
// Model: the caller 0x005954AD's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x005959AB binds this address as ??1?$deque@PAVCComponent@NUISystem@@@std@@QAE@XZ
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CMANAGER_CLEAR
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"

#pragma optimize("s", on)
template  std::_Deque_base<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::~_Deque_base<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >();
