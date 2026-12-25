// CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase() -- drop the particle simulations, then destroy the array and the base
// Leaf: ??1CEngineClothSimulationMeshBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81E60, 57 bytes, thiscall, plain `ret`. Called only from 0x00B84170, the deleting destructor of StaticMesh.
// Identity (proven): it stores the table 0x012A3924 (RTTI .?AVCEngineClothSimulationMeshBase@@). It is the only destructor of these classes that somebody wrote (compgen=0 in Ego_r.pdb and
//   FableWin.pdb), and it stands between the constructors of MeshBase and StaticMesh, as in the source file. The implicit ~StaticMesh does nothing of its own, so 0x00B84170 calls this one.
//   Was ??1CEngineClothSimulationStaticMesh@@UAE@XZ.
// Callees: ClearParticleSims 0x00B81D60, std::__destroy_aux 0x00B833F0, free 0x00BFEA14, ~CBaseClassNonCopyable 0x0099A300.
// Source: the unit 0x00B81AD0 defines this destructor as an ordinary function (both PDBs: Engine_Simulation_Manager.obj); it is included below with no code of its own.
#include "../src/compiled/00/b8/CEngineClothSimulationMeshBase_CEngineClothSimulationMeshBase_00b81ad0.cpp"
