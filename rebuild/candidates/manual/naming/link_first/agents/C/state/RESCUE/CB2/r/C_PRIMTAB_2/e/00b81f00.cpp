// CEngineClothSimulation2DAnimatedMesh::CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo*, unsigned long, CEngineInternalPrimitiveAnimatedMesh*) -- pass the three arguments to the constructor of AnimatedMesh
// Leaf: ??0CEngineClothSimulation2DAnimatedMesh@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitiveAnimatedMesh@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81F00, 37 bytes, thiscall, `ret 0Ch`.
// Identity (proven): it stores the table 0x012A39EC (RTTI .?AVCEngineClothSimulation2DAnimatedMesh@@) after the constructor 0x00B81AD0 of CEngineClothSimulationMeshBase (the one of AnimatedMesh is expanded); the name is in Ego_r.pdb and FableWin.pdb.
// Source: the unit 0x00B81AD0 defines this constructor as an ordinary function (both PDBs: Engine_Simulation_Manager.obj); it is included below with no code of its own.
#include "../src/compiled/00/b8/CEngineClothSimulationMeshBase_CEngineClothSimulationMeshBase_00b81ad0.cpp"
