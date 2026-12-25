// CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()
// Leaf: ??1CEngineClothSimulationMeshBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81E60, 57 bytes: ClearParticleSims, then the vector's destructor.
// Name: it stands between ClearParticleSims 0x00B81D60 and the constructor 0x00B81EA0, as in Ego_r.pdb (0x00A2AAB0, 0x00A2AF30, 0x00A2AF90).
//   The unit writes this destructor there, and the call of the deleting destructor 0x00B84170 goes to it.
// TU: VC7.1 writes it with the class table, in the unit of 0x00B81AD0, included below with no code of its own (Option S).
#include "../src/compiled/00/b8/CEngineClothSimulationMeshBase_CEngineClothSimulationMeshBase_00b81ad0.cpp"
