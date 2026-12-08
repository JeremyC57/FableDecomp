// CCountedPointer<CCreatureInteraction>::DeleteData(void* data) -- the counted pointer's per-type deleter for a creature interaction: destroy it and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCCreatureInteraction@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00668E20, 23 bytes (+ int3 padding), static __fastcall (the object in ecx), plain `ret`.
// Name (NFB9 2026-12-08, run dd2_ci; was the made-up `@OnDie@4` with a local `struct T { void Cleanup_008631a0(); }` stand-in): Ego_r.pdb
//   0x00545440 and FableWin.pdb 0x01DA67E0 ?DeleteData@?$CCountedPointer@VCCreatureInteraction@@@@SIXPAX@Z (one name per address in each PDB).
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x00668E20` in Reset 0x00669440 (the count block's DeleteFunc; Ego_r 0x00545640 +
//   FableWin 0x01DA3F90 ?Reset@?$CCountedPointer@VCCreatureInteraction@@@@QAEXPAVCCreatureInteraction@@@Z), called by
//   CThingCreatureBase::NewCreatureInteraction 0x00662970 after `new` 8 + ??0CCreatureInteraction 0x00863200. The body calls
//   ~CCreatureInteraction 0x008631A0, then operator delete 0x00BFE9BC: a DeleteData, not a boost::checked_delete (no scoped_ptr<CCreatureInteraction>
//   in any PDB name set). Not an ICF fold: one name per address in each PDB, and the call target is CCreatureInteraction's own destructor (whose
//   other caller is its ??_G 0x006685F0).
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`; FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL declares the
//   destructor out of line so it is called; explicit instantiation of the member alone (the 0x00443500 / 0x00AECCA0 form).
#define FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL
#include "engine/CCreatureInteraction.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CCreatureInteraction>::DeleteData(void*);
