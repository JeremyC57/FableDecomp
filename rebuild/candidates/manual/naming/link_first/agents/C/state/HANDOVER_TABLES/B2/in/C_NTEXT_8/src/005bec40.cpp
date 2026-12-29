// CItem::CItem(long type, long count, const CPerItemData* data, long price) -- the item type, count and average price stored, the counted per-item data cleared and, when source data is given, a 0x24-byte CPerItemData copy (operator new @ 0x00BFEA1A, null-checked; copy constructor @ 0x005C14C4) handed to the counted pointer (Reset @ 0x005C1946)
// Leaf: ??0CItem@NInventory@@QAE@JJPBVCPerItemData@1@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BEC40, length 82 bytes.
// Shape: the EBP frame, `and dword ptr [edi],0` pairs for the counted pointer, the null-checked `new`, `ret 10h`.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22   // Reset declared only
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CComponent; class CList; }
namespace NInventory {
// The shared CPerItemData leaves its copy constructor to the compiler, and this file would then hold a second body of 0x005C14C4.
class CPerItemData {                               // 0x24 bytes
    unsigned char _body[0x24];
public:
    CPerItemData(const CPerItemData& other);       // 0x005C14C4
};
}
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {
CItem::CItem(long type, long count, const CPerItemData* data, long price)
    : ItemType(type), NumberOfItems(count), PPerItemData(), AverageBoughtPrice(price)
{
    if (data)
        PPerItemData.Reset(new CPerItemData(*data));
}
}
