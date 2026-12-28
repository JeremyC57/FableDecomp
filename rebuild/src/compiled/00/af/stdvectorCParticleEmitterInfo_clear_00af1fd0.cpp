// std::vector<NParticleEngine::CParticleEmitterInfo>::clear() -- destroy all records and keep the memory
// Leaf: ?clear@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1FD0, 49 bytes; nothing in Fable.exe refers to it.
// The object of the row 0x00AF15B0, CParticleDataBank::Close, writes it and has it expanded.
// Name: stands in FableWin.pdb and Ego_d.pdb; public. The body is STLport 4.6 stl/_vector.h.
// Callees: std::__copy 0x00AF1CE0, std::__destroy_aux 0x00AF1D90 (clear() is erase(begin(), end())).
#include "../src/compiled/00/af/NParticleEngineCParticleDataBank_Close_00af15b0.cpp"
