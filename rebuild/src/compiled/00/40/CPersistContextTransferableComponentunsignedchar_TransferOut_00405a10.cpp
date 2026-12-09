// CPersistContext_TransferableComponent<unsigned char>::TransferOut(CPersistContext&, CCharString&) -- widens the value behind Object to a long local and hands
//   its address to the long writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@E@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF525, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot-0 virtual of engine/
//   CPersistContext_TransferableComponent.h (both PDBs, @@EAE), in the landed 0x006421F0 form (template member definition + explicit
//   instantiation). Was the row-local struct's ?TransferOut@CPersistContext_TransferableComponent@@UAEXPAVCPersistContext@@PAVCCharString@@@Z.
//   The callee keeps its HEAD spelling (stand-in, unchanged here).
class CPersistContext;
class CCharString;
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = *Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}
template void CPersistContext_TransferableComponent<unsigned char>::TransferOut(CPersistContext& context, CCharString& out);
