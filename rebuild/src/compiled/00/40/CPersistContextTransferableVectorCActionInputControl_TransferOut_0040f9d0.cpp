// void CPersistContext_TransferableVector<CActionInputControl>::TransferOut(CPersistContext&, CCharString&, long) -- writes element `index` of the vector through a CPersistTraits<CActionInputControl> (0x0040FA20)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040F9D0, slot 2 of the vftable of CPersistContext_TransferableVector<CActionInputControl>.
// Name evidence: Ego_r.pdb 0x0040C970 + FableWin.pdb 0x0189A030 ?TransferOut@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x00615920). The trait writer takes a non-const reference for this T
//   (Ego_r / FableWin spelling of 0x0040FA20): engine/CPersistTraits.h opt-in FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT_NONCONST.
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT_NONCONST
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CActionInputControl.h"
template <> void CPersistTraits<CActionInputControl>::TransferOut(CPersistContext& context, CCharString& out, CActionInputControl& value);   // 0x0040FA20
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CActionInputControl>::TransferOut(CPersistContext&, CCharString&, long);
