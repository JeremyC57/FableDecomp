// `dynamic initializer for 'CEngineClothSimulationMeshBase::StaticParticleSims'' -- the static (0x014378B8) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012248D0, 12 bytes: `push 0x0122ad80 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb Engine_Simulation_Manager.obj and FableWin.pdb have `dynamic initializer for 'CEngineClothSimulationMeshBase::StaticParticleSims''; the landed exit destructor 0x0122AD80 names the same static (kit E4_STATICS_1; was g_CStatic_0122ad80_0122ad80).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/global_E2_0122ad80.cpp"
