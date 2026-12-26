// CEngineInternalPrimitiveStaticMesh::`scalar deleting destructor'(unsigned int) -- calls ~CEngineInternalPrimitiveMeshBase (0x00BEBC50), the base whose destructor is the whole of this class's compiler-made one, then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveStaticMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA80F0.
// Identity: 0x00BA80F0 is slot 0 of the vftable 0x012A425C, which RTTI gives to CEngineInternalPrimitiveStaticMesh, and stands nowhere else in the image; Ego_d.pdb gives the name (one PDB); Ego_r.pdb and FableWin.pdb and Ego_d.pdb name the class.
// Option S thin row: the landed unit 0x00BA7820 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_CreateInternalPrimitive_00ba7820.cpp"
