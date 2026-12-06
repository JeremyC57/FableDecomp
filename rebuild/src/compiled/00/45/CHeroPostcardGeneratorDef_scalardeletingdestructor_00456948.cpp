// CHeroPostcardGeneratorDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CHeroPostcardGeneratorDef
//   (implicit; it only runs ~CParentDefClassBase 0x00430300), then operator delete 0x00BFE9BC when bit 0 of flags is set; returns this
// Leaf: ??_GCHeroPostcardGeneratorDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456948, 28 bytes, thiscall, `ret 4`, /Os (`pop ecx`). Identity: slot 0 of CHeroPostcardGeneratorDef's vftable
//   0x01233CB4 (RTTI .?AVCHeroPostcardGeneratorDef@@); Ego_r.pdb + FableWin.pdb name sets ??_GCHeroPostcardGeneratorDef@@UAEPAXI@Z.
//   Was ?CHeroPostcardGeneratorDef_scalar_deleting_destructor@@YIPAXPAVCHeroPostcardGeneratorDef@@HI@Z (free stand-in; respelt, agent DEF7
//   runs/cuiicons, NAME_FIXES_QUEUE PRIORITY def9).
// TU: VC7.1 emits ??_G as a pick-any COMDAT beside the vftable, only in a TU whose code stores the vptr. The landed CHeroPostcardGeneratorDef::Alloc
//   0x0045D613 (/Os, R1 implicit ctor inlined) stores vftable 0x01233CB4, so this function is produced by that translation unit, included below with
//   no code of its own (the Option S thin-row pattern, NF422 ctor-owned units; precedent 0x004340B0 CEngineDef ??_G).
#include "../src/compiled/00/45/CHeroPostcardGeneratorDef_Alloc_0045d613.cpp"
