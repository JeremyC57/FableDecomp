// CEngineInternalPrimitiveMorphedStaticMesh::`scalar deleting destructor'(unsigned int) -- calls ~CEngineInternalPrimitiveMorphInfo (0x00BAA2B0) for the member Morph, then ~CEngineInternalPrimitiveMeshBase (0x00BEBC50), then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveMorphedStaticMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAA380.
// Identity: 0x00BAA380 is slot 0 of the vftable 0x012A51B4, which RTTI gives to CEngineInternalPrimitiveMorphedStaticMesh, and stands nowhere else in the image; Ego_r.pdb and FableWin.pdb give the name; Ego_r.pdb and FableWin.pdb and Ego_d.pdb name the class.
// Option S thin row: the landed unit 0x00BA7820 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_CreateInternalPrimitive_00ba7820.cpp"
