// NScript::CQ_RansomVictimScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCQ_RansomVictimScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DEBC90, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c681): slot 0 of vtable 0x012DCE70 (its only reference); calls the dtor 0x00DEBCB0 proven in this chunk, then operator delete on flag bit 0 (scalar shape).
// Callees: NScript::CQ_RansomVictimScript::~CQ_RansomVictimScript 0x00DEBCB0 (??1CQ_RansomVictimScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00DE0320 emits both and is included with no code of its own.
#include "../src/compiled/00/de/NScriptCQRansomVictimScript_CQRansomVictimScript_00de0320.cpp"
