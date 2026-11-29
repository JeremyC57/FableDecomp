// NParticleEngine::`dynamic atexit destructor for 'PEmitterDatabase'' -- the inline ~CCountedPointer on the static NParticleEngine::PEmitterDatabase at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AB70, 57 bytes; registered with atexit by the dynamic initializer 0x012244B0.
// Identity (NF503, R502-7 (b)): the static at 0x013D2E14 is ?PEmitterDatabase@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'NParticleEngine::PEmitterDatabase'' in particle_engine.obj.
//   Was the stand-in ?Release_013d2e14@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x012244B0): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122ab700122ab70_012244b0.cpp"
