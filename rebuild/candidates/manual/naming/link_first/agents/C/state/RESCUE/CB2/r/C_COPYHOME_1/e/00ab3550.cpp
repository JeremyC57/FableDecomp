// C3DAnimationBuilder::`scalar deleting destructor'(unsigned int) -- destroys the prefixes, then the base, and frees the object when bit 0 of the flags is set
// Leaf: ??_GC3DAnimationBuilder@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3550, slot 0 of the vftable 0x0129E9C8, which RTTI gives to C3DAnimationBuilder.
// Callees: ~CArray<CCharString> 0x00414EF0 (AddedBonePrefixes +0x04), ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Option S thin row: the landed constructor 0x00AB1660 stores the vftable and so emits this function as a pick-any COMDAT with retail's bytes.
#include "../src/compiled/00/ab/C3DAnimationBuilder_C3DAnimationBuilder_00ab1660.cpp"
