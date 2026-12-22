// CAmbientTriggerPlaceVisitor::CAmbientTriggerPlaceVisitor(CAmbientSource* source) -- store the source that sends the visitor
// Leaf: ??0CAmbientTriggerPlaceVisitor@@QAE@PAVCAmbientSource@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47010, 18 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CVtable_012b7e58::`vftable' ; mov [eax+0x4],ecx ; ret 4
// Identity: stores the vtable 0x012B7E58; the only caller is CAmbientSource::UpdateTriggers 0x00C47260. libpk has no PDB or RTTI; the class name is descriptive.
// The constructor comes from the unit of its caller, which needs the body for its register use; no code of its own.
#include "../src/compiled/00/c4/CAmbientSource_UpdateTriggers_00c47260.cpp"
