// NScript::CQ_MinionCampScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCQ_MinionCampScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA2F70, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c681): slot 0 of vtable 0x012D6C60 (its only reference); calls the dtor 0x00DA2F90 proven in this chunk, then operator delete on flag bit 0 (scalar shape).
// Callees: NScript::CQ_MinionCampScript::~CQ_MinionCampScript 0x00DA2F90 (??1CQ_MinionCampScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00D9E210 emits both and is included with no code of its own.
#include "../src/compiled/00/d9/NScriptCQMinionCampScript_CQMinionCampScript_00d9e210.cpp"
