// CEngineInternalPrimitiveChanger::`scalar deleting destructor'(unsigned int) -- calls ~CEngineInternalPrimitiveChanger, then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveChanger@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC5F30.
// Identity: 0x00BC5F30 is slot 0 of the vftable 0x012A662C, which RTTI gives to CEngineInternalPrimitiveChanger, and stands nowhere else in the image; both FableWin.pdb and Ego_d name the class.
// Option S thin row: the landed unit 0x00BC5B70 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/bc/CEnginePrimitiveChangerManager_CreateInternalPrimitive_00bc5b70.cpp"
