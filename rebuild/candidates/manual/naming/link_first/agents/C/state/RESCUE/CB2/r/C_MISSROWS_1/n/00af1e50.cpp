// std::vector<NParticleEngine::CParticleEmitterInfo>::erase(first, last) -- move the records behind the range down and destroy the ones left over
// Leaf: ?erase@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEPAVCParticleEmitterInfo@NParticleEngine@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1E50, 57 bytes; nothing in Fable.exe refers to it.
// The object of the row 0x00AF15B0 writes it, whose clear() is erase(begin(), end()).
// Name: STLport 4.6 stl/_vector.h. FableWin.pdb and Ego_d.pdb have erase of this vector with iterator classes in its signature, because they are of programs with another STL library; STLport's iterator is a pointer.
// Callees: std::__copy 0x00AF1CE0, std::__destroy_aux 0x00AF1D90.
#include "../src/compiled/00/af/NParticleEngineCParticleDataBank_Close_00af15b0.cpp"
