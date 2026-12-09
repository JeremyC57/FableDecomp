// CPersistContext_TransferableComponent<EHeroCentreDoorType>::TransferOut(CPersistContext&, CCharString&) -- widens the enum behind Object to a long local and hands its address to the long writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroCentreDoorType@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableComponent.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x0077FDC0.
class CPersistContext;
enum EHeroCentreDoorType { };                          // no engine header declares it; 4-byte enum (the TransferableComponent element)
#include "engine/CPersistContext_TransferableComponent.h"
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOut_009e2560`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = *Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}
template void CPersistContext_TransferableComponent<EHeroCentreDoorType>::TransferOut(CPersistContext& context, CCharString& out);
