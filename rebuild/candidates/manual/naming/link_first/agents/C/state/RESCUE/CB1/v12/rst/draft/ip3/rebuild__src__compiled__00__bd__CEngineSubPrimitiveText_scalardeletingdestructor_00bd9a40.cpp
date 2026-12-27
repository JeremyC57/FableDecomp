// CEngineInternalPrimitiveMorphedAnimatedMesh::`scalar deleting destructor'(unsigned int) -- calls ~CEngineInternalPrimitiveMorphInfo (0x00BAA2B0) for the member Morph, then ~CEngineInternalPrimitiveAnimatedMesh (0x00BD9250), then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveMorphedAnimatedMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9A40.
// Identity: 0x00BD9A40 is slot 0 of the vftable 0x012A7C04, which RTTI gives to CEngineInternalPrimitiveMorphedAnimatedMesh, and stands nowhere else in the image; Ego_d.pdb gives the name (one PDB); Ego_r.pdb and FableWin.pdb and Ego_d.pdb name the class.
// Option S thin row: the landed unit 0x00BD9940 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/bd/CEngineInternalPrimitiveMorphedAnimatedMesh_CEngineInternalPrimitiveMorphedAnimatedMesh_00bd9940.cpp"
