// CGridCursorComparator::LessThanKey(const float& key, const CGridCursor* b) const -- whether key is below item b's float key
// Leaf: ?LessThanKey@CGridCursorComparator@@UBEHABMPBUCGridCursor@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2B7E0, thiscall (this unused), `ret 8`, int result (`mov eax,1` / `xor eax,eax`).
// Descriptive. Slot 3 at 012b4340 and 012b4460 tests strict ordering of a probe against a value. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780.
// Shape: the x87 compare of the two floats (`fucompp` for ==, `fcomp` for <) and the two return blocks.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

class CGridCursorComparator {                        // comparator; this unused (vtables 0x012B4340 / 0x012B4460)
public:
    virtual int Equal(const CGridCursor* a, const CGridCursor* b) const;   // slot 0
    virtual int Less(const CGridCursor* a, const CGridCursor* b) const;    // slot 1
    virtual int EqualToKey(const float& key, const CGridCursor* b) const;            // slot 2
    virtual int LessThanKey(const float& key, const CGridCursor* b) const;           // slot 3
};

int CGridCursorComparator::LessThanKey(const float& key, const CGridCursor* b) const
{
    return key < b->CellSize;
}