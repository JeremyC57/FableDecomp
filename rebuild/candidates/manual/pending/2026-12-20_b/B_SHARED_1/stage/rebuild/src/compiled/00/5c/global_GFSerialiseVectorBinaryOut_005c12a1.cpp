// GFSerialiseVectorBinaryOut(CDataOutputStream& stream, const vector<NInventory::CItem>& value) -- write the count, then every item through its traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCItem@NInventory@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C12A1, length 89 bytes (__fastcall stream, value).
// Callees: CDataOutputStream::WriteLong 0x00993EB0, CItem traits TransferBinaryOut 0x005C0A98.
// Model: engine/CDataOutputStream.h with a methods-only writer adapter; NInventory::CItem is a local model (see 005C2AD8:
//   engine/CItem.h flattens the counted pointer).
// Shape: `#pragma optimize("s", on)`; the count is `value.size()` (`idiv` by 0x14); the traits holds a DefaultVal.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#define CDataOutputStream CDataOutputStreamLayout
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "engine/CDataOutputStream.h"
#undef CDataOutputStream

class CDataOutputStream : public CDataOutputStreamLayout
{
public:
    void WriteSLONG(long);   // 0x00993EB0
};
struct SCountBlock;
#include "engine/CCountedPointer.h"
namespace NInventory {
class CPerItemData;
class CItem { public:
    long ItemType;
    long NumberOfItems;
    CCountedPointer<CPerItemData> PPerItemData;
    long AverageBoughtPrice;
    CItem() : ItemType(0), NumberOfItems(0), AverageBoughtPrice(0) { }
};
}
template <class T> class CPersistTraits {
public:
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferBinaryOut(CDataOutputStream& stream, const T& value);           // 0x005C0A98
};
template <class T>
void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, value[i]);
}
template void __fastcall GFSerialiseVectorBinaryOut<NInventory::CItem>(CDataOutputStream& stream, std::vector<NInventory::CItem>& value);
