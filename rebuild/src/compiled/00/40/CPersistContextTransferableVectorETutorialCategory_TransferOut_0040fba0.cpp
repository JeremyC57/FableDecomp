// CPersistContext_TransferableVector<ETutorialCategory>::TransferOut(CPersistContext&, CCharString&, long) -- copies element `index` into a long local and hands its address to the long writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@W4ETutorialCategory@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableVector.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x0040FBA0.
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "engine/ETutorialCategory.h"
#include "engine/CPersistContext_TransferableVector.h"
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
// HEAD's row-local long traits, kept unchanged (debt as at HEAD; engine/CPersistTraits.h declares no inline copy-and-forward writer):
// the inline call's argument evaluation gives retail's index-before-first load order.
template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferOut(CPersistContext* context, CCharString* out, T* value) { T v = *value; CPersistTraitsSLONG::TransferOut(*context, *out, v); }
};
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<long> traits;
    traits.TransferOut(&context, &out, (long*)&(*TransVector)[index]);
}
template void CPersistContext_TransferableVector<ETutorialCategory>::TransferOut(CPersistContext&, CCharString&, long);
