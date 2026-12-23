// CLocalDetailPrimitiveRepeatedMesh::`scalar deleting destructor'(unsigned int flags) -- the virtual destructor, then (bit 0) the class operator delete: the block goes back to the landscape memory
//   manager; returns this
// Leaf: ??_GCLocalDetailPrimitiveRepeatedMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFBC50, 38 bytes, thiscall, `ret 4`; slot 0 of the class table 0x012A82AC (RTTI .?AVCLocalDetailPrimitiveRepeatedMesh@@).
// Callees: ~CLocalDetailPrimitiveRepeatedMesh 0x00BFAAE0; the class's static __fastcall operator delete (FableWin.pdb ??3CLocalDetailPrimitiveRepeatedMesh@@SIXPAX@Z), inline here:
//   CEngineLandscapeMemoryManager::FreeVirtual 0x00BD9B90 on the manager at +0x6B0 of NEngineInternal::GPLandscapeRenderer 0x01436EA8.
// TU: VC7.1 emits this function beside the class table, in the unit of the constructor 0x00BFAA80, included below with no code of its own (thin row). Was a row-local class with a constructor
//   made up to bring the table out.
#include "../src/compiled/00/bf/CLocalDetailPrimitiveRepeatedMesh_CLocalDetailPrimitiveRepeatedMesh_00bfaa80.cpp"
