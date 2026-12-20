// void CPersistContext_TransferableComponent<short>::TransferOut(class CPersistContext &, class CCharString &) -- writes the component as a whole number through the long writer CPersistTraitsSLONG::TransferOut 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@F@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CBD30, slot 0 of the vftable of CPersistContext_TransferableComponent<short>.
// Name evidence: Ego_r.pdb 0x004CDC70 + FableWin.pdb 0x01D03120 ?TransferOut@?$CPersistContext_TransferableComponent@F@@EAEXAAVCPersistContext@@AAVCCharString@@@Z; retail symbol map tier P2 (byt,vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferOut override of
//   engine/CPersistContext_TransferableComponent.h, template member definition + explicit instantiation (as the landed 0x004AA340).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext_TransferableComponent.h"
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = *Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}
template void CPersistContext_TransferableComponent<short>::TransferOut(CPersistContext& context, CCharString& out);
