// CEngineClothSimulationAnimatedMesh::~CEngineClothSimulationAnimatedMesh() -- the implicit destructor, with ~CEngineClothSimulationMeshBase expanded
// Leaf: ??1CEngineClothSimulationAnimatedMesh@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B84030, 57 bytes, thiscall, plain `ret`. Called only from 0x00B841E0, the deleting destructor of 2DAnimatedMesh.
// Identity: 2DAnimatedMesh derives from AnimatedMesh in both PDBs, and its implicit destructor does nothing of its own, so the compiler calls the one of the direct base. The unit's object has
//   ??1CEngineClothSimulationAnimatedMesh@@UAE@XZ at that place and has no destructor of 2DAnimatedMesh. Was ??1CEngineClothSimulation2DAnimatedMesh@@UAE@XZ.
// Callees: as 0x00B81E60.
// Source: the compiler writes this function in the unit 0x00B81AD0, included below with no code of its own.
#include "../src/compiled/00/b8/CEngineClothSimulationMeshBase_CEngineClothSimulationMeshBase_00b81ad0.cpp"
