// void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext&, CCharString&, long) -- writes element `index` of the vector through a CPersistTraits<CTCInventoryMap::CUIMiniMapMarker> (0x00614080)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00614000, 120 bytes, slot 2 of the vftable of CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>.
// Name evidence: Ego_r.pdb 0x00665400 + FableWin.pdb 0x020C65E0; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z (group-1 collision).
//   Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferOut 0x00614080, declared as an explicit specialization.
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
template <> void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext& context, CCharString& out, const CTCInventoryMap::CUIMiniMapMarker& value);   // 0x00614080
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext&, CCharString&, long);
