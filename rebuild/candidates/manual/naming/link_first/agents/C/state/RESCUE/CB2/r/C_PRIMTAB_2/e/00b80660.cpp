// CParticleContext::CParticleContext() -- the base's constructor, then this class's table
// Leaf: ??0CParticleContext@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B80660, 18 bytes. Table 0x012A38E0 (RTTI .?AVCParticleContext@@). Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Identity: both PDBs flag the constructor as made by the compiler (compgen=1: Ego_r.pdb class 0x589CA, FableWin.pdb class 0x658DF) and have it in Engine_Simulation_Manager.obj. Nothing in
//   Fable.exe calls it: CEngineSimulationBase's constructor 0x00B80900 has it expanded, and the store of the table 0x012A38E0 is dropped there because the derived class stores its own next.
// Source: the empty body in engine/CParticleContext.h (FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY). The compiler writes it into the unit 0x00B81AD0, included below with no code of its own.
#include "../src/compiled/00/b8/CEngineClothSimulationMeshBase_CEngineClothSimulationMeshBase_00b81ad0.cpp"
