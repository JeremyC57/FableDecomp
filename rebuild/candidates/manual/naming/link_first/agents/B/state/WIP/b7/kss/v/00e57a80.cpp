// NScript::CV_BookCollectingScript::`scalar deleting destructor'(unsigned int) -- ~CV_BookCollectingScript 0x00E57AA0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCV_BookCollectingScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E57A80, 30 bytes, thiscall, `ret 4`; slot 0 of the vftable 0x012E5EFC, which only the constructor 0x00E54310 stores.
// Name: the destructor and the constructor are landed under their PDB names; this is the only caller of the destructor.
// TU: VC7.1 emits it beside the vftable, in a unit that defines the constructor: 0x00E57AA0, included below with no code of its own (Option S, the
//   landed form of 0x00C3CB00).
#include "../src/compiled/00/e5/NScriptCVBookCollectingScript_CVBookCollectingScript_00e57aa0.cpp"
