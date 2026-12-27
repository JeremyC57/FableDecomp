// NScript::CV_BordelloScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCV_BordelloScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E46A30, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c681): slot 0 of vtable 0x012E38B0 (its only reference); calls the dtor 0x00E46A50 proven in this chunk, then operator delete on flag bit 0 (scalar shape).
// Callees: NScript::CV_BordelloScript::~CV_BordelloScript 0x00E46A50 (??1CV_BordelloScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00E398F0 emits both and is included with no code of its own.
#include "../src/compiled/00/e3/NScriptCVBordelloScript_CVBordelloScript_00e398f0.cpp"
