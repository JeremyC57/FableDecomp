// CEngineInternalPrimitiveOcclusionGroup::`scalar deleting destructor'(unsigned int) -- has the empty destructor of the class expanded (it stores the table), calls ~CEngineInternalPrimitiveOcclusionBase (0x00B9C660), then deletes when bit 0 of the flags is set
// Leaf: ??_GCEngineInternalPrimitiveOcclusionGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BACD50.
// Identity: 0x00BACD50 is slot 0 of the vftable 0x012A5364, which RTTI gives to CEngineInternalPrimitiveOcclusionGroup, and stands nowhere else in the image; Ego_d.pdb gives the name (one PDB); Ego_r.pdb and FableWin.pdb and Ego_d.pdb name the class.
// Option S thin row: the landed unit 0x00BACC00 constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/ba/CEngineInternalPrimitiveOcclusionGroup_CEngineInternalPrimitiveOcclusionGroup_00bacc00.cpp"
