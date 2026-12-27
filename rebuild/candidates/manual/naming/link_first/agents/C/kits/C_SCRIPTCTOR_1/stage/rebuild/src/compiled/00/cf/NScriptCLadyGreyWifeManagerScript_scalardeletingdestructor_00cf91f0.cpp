// NScript::CLadyGreyWifeManagerScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCLadyGreyWifeManagerScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CF91F0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c681): slot 0 of vtable 0x012C6C10 (its only reference); calls the dtor 0x00CF9210 proven in this chunk, then operator delete on flag bit 0 (scalar shape).
// Callees: NScript::CLadyGreyWifeManagerScript::~CLadyGreyWifeManagerScript 0x00CF9210 (??1CLadyGreyWifeManagerScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00CF88C0 emits both and is included with no code of its own.
#include "../src/compiled/00/cf/NScriptCLadyGreyWifeManagerScript_CLadyGreyWifeManagerScript_00cf88c0.cpp"
