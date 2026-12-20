// void CPersistContext_TransferableComponent<enum ECrimeSeverity>::TransferOut(class CPersistContext &, class CCharString &) -- writes the component as a whole number through the long writer CPersistTraitsSLONG::TransferOut 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4ECrimeSeverity@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B41A0, slot 0 of the vftable of CPersistContext_TransferableComponent<ECrimeSeverity>.
// Name evidence: FableWin.pdb 0x019AC021 ?TransferOut@?$CPersistContext_TransferableComponent@W4ECrimeSeverity@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferOut override of
//   engine/CPersistContext_TransferableComponent.h, template member definition + explicit instantiation (as the landed 0x004AA340).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext_TransferableComponent.h"
enum ECrimeSeverity { };   // global enum (FableWin.pdb W4ECrimeSeverity@@), as the landed 0x007B4180; enumerators not needed here
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = *Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}
template void CPersistContext_TransferableComponent<ECrimeSeverity>::TransferOut(CPersistContext& context, CCharString& out);
