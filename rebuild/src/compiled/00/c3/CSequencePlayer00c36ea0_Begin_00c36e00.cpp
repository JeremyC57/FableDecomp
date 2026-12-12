// CGridCursor::Begin(CVector3* origin) -- wrap the cell origin in a CVtable_012b51d0 visitor and hand its address to the item collection embedded at +0x10 (virtual slot 10)
// Leaf: ?Begin@CGridCursor@@QAEXPAUCVector3@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36E00, 77 bytes, thiscall, `ret 4`, EH state 0 while the visitor lives.
// Identity (descriptive, style): libpk has no PDB or RTTI. CGridCursor::UpdateCell 0x00C36EA0 calls this with &CellOrigin
//   (+0x40) after its optional Restart 0x00C36DB0. C32X s4ai: `this` is the shared libpk/CGridCursor.h cursor (was
//   CSequencePlayer_00c36ea0); the visitor keeps the name its landed constructor 0x00C36D60 carries (vtable 0x012B51D0).
// Callees: CVtable_012b51d0::CVtable_012b51d0(void*) 0x00C36D60; the collection's virtual slot 10 (+0x28) taking the visitor by address.
// Shape (family K061, representative 0x00C2BCF0): the landed CNavigatorSwitch::SendState 0x00C2A7A0 -- the visitor
//   constructor's body is compiled out of line earlier in this TU, so VC7.1 knows it leaves edx alone and parks `this`
//   there; the visitor's empty inline destructor emits no call.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

struct CVtable_012b51d0 {                                         // vtable 0x012B51D0, 8 bytes
    virtual void v00();
    CVtable_012b51d0(void* first);                               // 0x00C36D60
    ~CVtable_012b51d0() { }
    void* m_first;                                       // +0x04
};
// Same-TU body of the visitor constructor (retail 0x00C36D60, landed separately): kept out of line so that the caller
// sees its register use. Only Begin is graded from this file.
#pragma auto_inline(off)
CVtable_012b51d0::CVtable_012b51d0(void* first)
    : m_first(first)
{
}
#pragma auto_inline(on)
void CGridCursor::Begin(CVector3* origin)
{
    CVtable_012b51d0 visitor(origin);
    Items.ForEach(reinterpret_cast<CGridCursorVisitor*>(&visitor));
}
