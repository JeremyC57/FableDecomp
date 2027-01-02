// CGraphicDataBank::NotifyEntryUpdated(unsigned long a, unsigned long entry, const CArray<char>& data) -- when `entry` indexes the 44-byte entry vector at +0x1e0 and that entry's word at +0x24 is not -1, tell virtual slot 14 about it; then forward all three arguments to virtual slot 12
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD910, length 96 bytes.
// Callees: this bank's virtual slots 14 (+0x38: the entry) and 12 (+0x30: a, entry, data). Shape: the element count through the reciprocal multiply, the unsigned bounds
// test (`jae`), the entry address by `imul 2Ch`, `ret 0Ch`. Protected virtual (the mangled name).
// Leaf: ?NotifyEntryUpdated@CGraphicDataBank@@MAEXKKABV?$CArray@D@@@Z
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CGRAPHICINFO_ISVALID
#include "engine/CGraphicInfo.h"

void CGraphicDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data)
{
    if (index < GraphicList.size() && GraphicList[index].IsValid())
        NotifyEntryRemoved(index);
    NotifyEntryAdded(type, index, data);
}
