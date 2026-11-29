// NParticleEngine::`dynamic atexit destructor for 'PEmitterManager'' -- the inline ~CCountedPointer on the static NParticleEngine::PEmitterManager at exit: release the counted object through its
//   info block (delete function, then operator delete of the block) on the last reference, then null both words
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ABB0, 57 bytes; registered with atexit by the dynamic initializer 0x012244C0.
// Identity (NF503, R502-7 (b)): the static at 0x013D2E1C is ?PEmitterManager@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterManager@NParticleEngine@@@@A (tracker PDB spelling at that address; name sets:
//   Ego_d carved); Ego_r.pdb `dynamic atexit destructor for 'NParticleEngine::PEmitterManager'' in particle_engine.obj.
//   Was the stand-in ?Release_013d2e1c@@YAXXZ on a descriptive static.
// TU (Option S, owner 0x012244C0): the compiler emits this function as _$E2 from the static's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_gCStatic0122abb00122abb0_012244c0.cpp"
