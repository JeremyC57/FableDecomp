// CGridCursor::Begin(CVector3* origin) -- wrap the cell origin in a CGridBeginVisitor visitor and hand its address to the item collection embedded at +0x10 (virtual slot 10)
// Leaf: ?Begin@CGridCursor@@QAEXPAUCVector3@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the message is CGridBeginVisitor (libpk/CGridCursorVisitors.h).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36E00, 77 bytes, thiscall, `ret 4`, EH state 0 while the visitor lives.
// Identity (descriptive, style): libpk has no PDB or RTTI. CGridCursor::UpdateCell 0x00C36EA0 calls this with &CellOrigin
//   (+0x40) after its optional Restart 0x00C36DB0. C32X s4ai: `this` is the shared libpk/CGridCursor.h cursor (was
//   CSequencePlayer_00c36ea0); the visitor keeps the name its landed constructor 0x00C36D60 carries (vtable 0x012B51D0).
// Callees: CGridBeginVisitor::CGridBeginVisitor(void*) 0x00C36D60; the collection's virtual slot 10 (+0x28) taking the visitor by address.
// Shape (family K061, representative 0x00C2BCF0): the landed CNavigatorSwitch::SendState 0x00C2A7A0 -- the visitor
//   constructor's body is compiled out of line earlier in this TU, so VC7.1 knows it leaves edx alone and parks `this`
//   there; the visitor's empty inline destructor emits no call.
#include "libpk/CGridCursorVisitors.h"
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursor.h"

// Same-TU body of the visitor constructor (retail 0x00C36D60, landed separately): kept out of line so that the caller
// sees its register use. Only Begin is graded from this file.
#pragma auto_inline(off)
CGridBeginVisitor::CGridBeginVisitor(void* first)
    : Origin(static_cast<CVector3*>(first))
{
}
#pragma auto_inline(on)
CGridBeginVisitor::~CGridBeginVisitor()  // 0x00C37390
{
}

void CGridCursor::Begin(CVector3* origin)
{
    CGridBeginVisitor visitor(origin);
    Items.ForEach(&visitor);
}
