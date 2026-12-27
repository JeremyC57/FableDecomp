// NScript::CV_ExposeMayorScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCV_ExposeMayorScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7B2C0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c681): slot 0 of vtable 0x012E96CC (its only reference); calls the dtor 0x00E7B2E0 proven in this chunk, then operator delete on flag bit 0 (scalar shape).
// Callees: NScript::CV_ExposeMayorScript::~CV_ExposeMayorScript 0x00E7B2E0 (??1CV_ExposeMayorScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00E755F0 emits both and is included with no code of its own.
#include "../src/compiled/00/e7/NScriptCVExposeMayorScript_CVExposeMayorScript_00e755f0.cpp"
