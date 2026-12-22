// CGridCursorUpdateVisitor::CGridCursorUpdateVisitor(unsigned char flag) -- the 8-byte visitor: its vtable (0x012B4178) and the flag byte at +4
// Leaf: ??0CGridCursorUpdateVisitor@@QAE@E@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A620, 18 bytes, __thiscall, `ret 4`: mov eax,ecx ; mov cl,[esp+4] ;
//   mov dword ptr [eax],12B4178h ; mov [eax+4],cl ; ret 4
// Naming (sweep1, 2026-10-25): was landed as CTCPhysicsNavigator::EnableNavigator (a propagated manifest label); descriptive (no PDB or RTTI covers libpk).
//   The class is the visitor whose slot 0 is the landed CGridCursorUpdateVisitor::Visit 0x00C2A470; the class was CNavigatorStateMessage until kit GEN_VIS_1 (GEN5, 2026-12-22).
// TU: the only caller is CNavigatorSwitch::SendState 0x00C2A7A0. SendState keeps `this` in edx across the call, which VC7.1 does only when it compiled this
//   function's body before the caller in the same unit and the body is no pick-any copy (GEN5, 2026-12-22: six inline spellings give SendState 82 bytes
//   instead of 77). So retail defines the constructor in SendState's unit, and this row is that unit with no code of its own (Option S).
#include "../src/compiled/00/c2/CNavigatorSwitch_SendState_00c2a7a0.cpp"
