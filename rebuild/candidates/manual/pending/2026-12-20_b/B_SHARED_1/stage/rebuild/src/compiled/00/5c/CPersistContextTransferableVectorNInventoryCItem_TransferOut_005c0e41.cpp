// void CPersistContext_TransferableVector<NInventory::CItem>::TransferOut(CPersistContext&, CCharString&, long) -- writes element `index` of the vector through a CPersistTraits<NInventory::CItem> (0x005C0E81)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C0E41, 64 bytes, slot 2 of the vftable of CPersistContext_TransferableVector<NInventory::CItem>.
// Name evidence: Ego_r.pdb 0x0062369C + FableWin.pdb 0x02375503; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z (group-1 collision).
//   Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<NInventory::CItem>::TransferOut 0x005C0E81, declared as an explicit specialization.
// Size TU, as the HEAD row (retail `leave ; ret 0Ch`).
#pragma optimize("s", on)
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
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_NINVENTORY_CITEM_DEFAULT_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/NInventory_CTCInventoryBase.h"
template <> void CPersistTraits<NInventory::CItem>::TransferOut(CPersistContext& context, CCharString& out, const NInventory::CItem& value);   // 0x005C0E81
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<NInventory::CItem>::TransferOut(CPersistContext&, CCharString&, long);
