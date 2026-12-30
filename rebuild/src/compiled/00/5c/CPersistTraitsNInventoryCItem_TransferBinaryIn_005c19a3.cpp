// CPersistTraits<NInventory::CItem>::TransferBinaryIn(CMemoryDataInputStream& stream, NInventory::CItem& value) -- binary read of one inventory item
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCItem@NInventory@@@@QAEXAAVCMemoryDataInputStream@@AAVCItem@NInventory@@@Z
// NF64 (round 7, q10639): the local vector stand-in replaced by stlport/fable_containers.h std::vector<long>; resize kept out of line
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE), binding ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z at 0x004428F0 (landed self row).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets).
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C19A3, 1165 bytes, EBP frame, `ret 8` (traits `this` unused); same TU as the
//   landed GFSerialiseVectorBinaryIn 0x005C2AD8 (size TU: `#pragma optimize("s", on)`).
// Ego_r.pdb / FableWin.pdb: this leaf; NInventory::CPerItemData (retail 0x24 bytes: STLport vector<long> 0xC, NumberOfKills +0xC,
//   TimeWielded +0x10, BestTrophyWitnessesAheadToDate +0x14, QuestPersistent +0x18, QuestPersistentRefCount +0x1C,
//   BestFishWeight +0x20 -- the inline default ctor leaves the fish weight unset); ??0CItem@NInventory@@QAE@JJPBVCPerItemData@1@J@Z.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CDataInputStream::ReadString(unsigned long) 0x00996BE0,
//   vector<long>::resize(n, const long&) 0x004428F0, CCharString::operator!=(const char*) 0x0099E960 ("" 0x0122D70E,
//   "NULL" 0x012393E4), CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410,
//   ~CCharString 0x0099EAE0, NInventory::CItem::CItem 0x005BEC40, CItem::operator= 0x005C0C24,
//   CCountedPointer<CPerItemData> ReleaseData 0x005C04BF, free 0x00BFEA14 (the local vector's storage).
// Shape: a has-data byte, then (optionally) the per-item data block read into a frame-local CPerItemData whose address is
//   passed to the CItem ctor (pData declared first: its zero store leads the frame init); the augmentation index goes through
//   a named local so the call result is computed before the element address; the name/len/int temporaries live in the dead
//   stream-argument slot (stream is in ebx). All classes from the shared headers (the item classes from engine/NInventory_CTCInventoryBase.h).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA_CTOR
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CPersistTraits.h"

template<> void CPersistTraits<NInventory::CItem>::TransferBinaryIn(CMemoryDataInputStream& stream, NInventory::CItem& value)
{
    NInventory::CPerItemData* pData = 0;
    NInventory::CPerItemData data;
    if (stream.ReadType<unsigned char>()) {
        long count = stream.ReadType<long>();
        data.Augmentations.resize(count, 0);
        for (long i = 0; i < count; ++i) {
            long length = stream.ReadType<long>();
            CCharString name = stream.ReadString(length);
            if (name != "" && name != "NULL") {
                long index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
                data.Augmentations[i] = index;
            }
        }
        data.NumberOfKills = stream.ReadType<long>();
        data.TimeWielded = stream.ReadType<long>();
        data.BestTrophyWitnessesAheadToDate = stream.ReadType<long>();
        data.QuestPersistent = stream.ReadType<unsigned char>() != 0;
        data.QuestPersistentRefCount = stream.ReadType<long>();
        pData = &data;
    }
    CCharString name = stream.ReadString(stream.ReadType<long>());
    long type = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
    long number = stream.ReadType<long>();
    long price = stream.ReadType<long>();
    value = NInventory::CItem(type, number, pData, price);
}
// Template instances are compiled with the optimize mode at the end of the source. Their homes in Fable.exe (0x00440590, 0x004428F0) are /O2 /Oy bodies,
// so the command-line mode is restored here.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
