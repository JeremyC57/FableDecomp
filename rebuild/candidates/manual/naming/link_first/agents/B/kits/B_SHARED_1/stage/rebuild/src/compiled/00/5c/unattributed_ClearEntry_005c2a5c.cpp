// CPersistContext_TransferableVector<NInventory::CItem>::Resize(long size) -- resize the wrapped item vector, filling with the traits' default item
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2A5C, 48 bytes, thiscall `ret 4`; slot 1 of vftable 0x01253CA4 (RTTI
//   .?AV?$CPersistContext_TransferableVector@VCItem@NInventory@@@@; slots 0 / 2 / 3 = Size 0x005C0923, TransferOut 0x005C0E41, TransferIn 0x005C20D8).
// Identity (kit LF19_ELEM20RESIZE_1): Ego_r.pdb + FableWin.pdb ?Resize@?$CPersistContext_TransferableVector@VCItem@NInventory@@@@EAEXJ@Z. Was the
//   stand-in ?ClearEntry@CSoundPairTable_005c2a5c@@QAEXJ@Z (a mislabelled sound-pair model of the same bytes).
// Callees: vector<NInventory::CItem>::resize(size_type, const CItem&) @ 0x005C2A13, ReleaseData @ 0x005C04BF on the
//   default item's PPerItemData (+8; CItem's destructor is the implicit one, FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN).
// Shape: the generic body of the landed 0x0049B860 (CCharString instance): a CPersistTraits<NInventory::CItem> local whose DefaultVal is the
//   FableWin inline CItem() (five zero stores, FABLE_RETAIL_NINVENTORY_CITEM_DEFAULT_CTOR), then TransVector->resize(size, traits.DefaultVal).
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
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
#define FABLE_RETAIL_NINVENTORY_CITEM_DEFAULT_CTOR
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN          // CItem's implicit destructor (retail calls ReleaseData 0x005C04BF on +8)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    CPersistTraits<T> traits;
    TransVector->resize(size, traits.DefaultVal);
}
template void CPersistContext_TransferableVector<NInventory::CItem>::Resize(long);
