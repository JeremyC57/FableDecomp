// CAmbientVoiceGainVisitor::CAmbientVoiceGainVisitor(CAmbientEmitter* emitter) -- store the emitter that sends the visitor
// Leaf: ??0CAmbientVoiceGainVisitor@@QAE@PAVCAmbientEmitter@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44DA0, 18 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CVtable_012b7bbc::`vftable' ; mov [eax+0x4],ecx ; ret 4
// Identity: stores the vtable 0x012B7BBC; the only caller is CAmbientEmitter::Finish 0x00C44E30. libpk has no PDB or RTTI; the class name is descriptive.
// The constructor comes from the unit of its caller, which needs the body for its register use; no code of its own.
#include "../src/compiled/00/c4/CAmbientEmitter_Finish_00c44e30.cpp"
