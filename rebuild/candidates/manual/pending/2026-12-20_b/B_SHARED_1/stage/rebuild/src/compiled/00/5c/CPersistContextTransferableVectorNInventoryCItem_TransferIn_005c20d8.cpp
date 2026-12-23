// void CPersistContext_TransferableVector<NInventory::CItem>::TransferIn(CPersistContext&, CStringParser&, long) -- parses element `index` of the vector through a CPersistTraits<NInventory::CItem> (0x005C2118)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C20D8, 64 bytes, slot 3 of the vftable of CPersistContext_TransferableVector<NInventory::CItem>.
// Name evidence: Ego_r.pdb 0x00624943 + FableWin.pdb 0x02372E1F; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z (group-1 collision).
//   Form: the private TransferIn override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<NInventory::CItem>::TransferIn 0x005C2118, declared as an explicit specialization.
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
template <> void CPersistTraits<NInventory::CItem>::TransferIn(CPersistContext& context, CStringParser& parser, NInventory::CItem& value);   // 0x005C2118
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<NInventory::CItem>::TransferIn(CPersistContext&, CStringParser&, long);
