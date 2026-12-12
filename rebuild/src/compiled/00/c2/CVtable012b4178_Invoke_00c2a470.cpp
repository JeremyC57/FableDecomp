// CVtable_012b4178::Invoke(CGridCursor* cursor) -- run the cursor's update 0x00C371C0 with the flag byte the callback holds (+4)
// Leaf: ?Invoke@CVtable_012b4178@@UAEXPAUCGridCursor@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A470, 17 bytes, thiscall, `ret 4`.
// Identity (descriptive): slot 0 of the two-slot non-RTTI callback vtable 0x012B4178 (slot 1 its scalar deleting
//   destructor 0x00C2ABE0), stored only by its constructor 0x00C2A620 (vtable, then the byte argument at +4). libpk has
//   no PDB or RTTI, so the callback is named by its vtable. C32X s4ai: the target is the shared libpk/CGridCursor.h
//   cursor (was CUnprovenTarget_00c371c0).
// Callee: CGridCursor::Update 0x00C371C0 (thiscall, one dword argument tested for zero).
// Shape: the byte member is widened with `movzx` for the dword argument.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

class CVtable_012b4178 {                        // vtable 0x012B4178: { Invoke, scalar deleting destructor }
public:
    virtual void Invoke(CGridCursor* cursor);
    unsigned char m_flag;                       // +0x04
};

void CVtable_012b4178::Invoke(CGridCursor* cursor)
{
    cursor->Update(m_flag);
}
