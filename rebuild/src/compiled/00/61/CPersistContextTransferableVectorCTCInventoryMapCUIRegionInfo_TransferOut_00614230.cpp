// void CPersistContext_TransferableVector<class CTCInventoryMap::CUIRegionInfo>::TransferOut(class CPersistContext &, class CCharString &, long) -- writes element `index` of the vector through a CPersistTraits<CTCInventoryMap::CUIRegionInfo> (0x00614290)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00614230, slot 2 of the vftable of CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>.
// Name evidence: Ego_r.pdb 0x00665610 + FableWin.pdb 0x020C8710 ?TransferOut@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x00615920).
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
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CTCInventoryMap.h"
template <> void CPersistTraits<CTCInventoryMap::CUIRegionInfo>::TransferOut(CPersistContext& context, CCharString& out, const CTCInventoryMap::CUIRegionInfo& value);   // 0x00614290
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::TransferOut(CPersistContext&, CCharString&, long);
