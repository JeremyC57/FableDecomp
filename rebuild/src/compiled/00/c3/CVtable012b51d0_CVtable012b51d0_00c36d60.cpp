// CGridBeginVisitor::CGridBeginVisitor(CVector3* origin) -- stores the class table and keeps the address of the cell origin at +0x04
// Leaf: ??0CGridBeginVisitor@@QAE@PAUCVector3@@@Z
// Flags: /EHsc
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ??0CVtable_012b51d0@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36D60, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CGridBeginVisitor::`vftable' ; mov [eax+0x4],ecx ; ret 4
// The base class has no constructor call here. The table is 0x012B51D0. The argument is a CVector3*: CGridCursor::Begin(CVector3*) 0x00C36E00 is
//   the only caller (0x00C36E23), and Visit 0x00C36C90 reads the coordinates through the member.
// Option S thin row: the unit of 0x00C36E00, which builds the visitor, emits this function.
#include "../src/compiled/00/c3/CSequencePlayer00c36ea0_Begin_00c36e00.cpp"
