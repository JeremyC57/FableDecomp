// NParticleEngine::CParticleSystem::DeleteAllParticles() -- for every particle: clear it, delete it and erase its list node (counting down); then clear the list and zero the count
// Leaf: ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF56E0, 138 bytes (padded to 144). Ego_r.pdb / FableWin.pdb
//   ?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ.
// Callees: CParticleSystem::ClearParticle(iterator&) @ 0x00AF5090 (the landed DeleteParticle 0x00AF5330 spelling), the
//   particle's virtual scalar deleting destructor (slot 0, `push 1`), free @ 0x00BFEA14 (each list node).
// Layout: as the landed same-TU sibling DeleteParticle 0x00AF5330: Particles (STLport list<CParticle*>, one header word) +0x1c,
//   NoActiveParticles +0x48.
// Shape: one loop iterator handed to ClearParticle by reference. ClearParticle (0x00AF5090) sits in this TU right above the
//   row; VC7.1 sees that its body only reads the iterator, so `it` stays in edi across the call (its frame home is refreshed
//   from edi after `it = erase(it)`: `mov edi,ebx ; mov [esp+0Ch],edi`).
// Option S thin row: the unit is the row of ClearParticle 0x00AF5090, with its real body; DeleteAllParticles stands there.
#include "../src/compiled/00/af/NParticleEngineCParticleSystem_ClearParticle_00af5090.cpp"
