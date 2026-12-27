// std::vector<NParticleEngine::CParticleEmitterInfo>::_M_fill_insert(position, n, x) -- STLport 4.6 vector.c: insert n copies of x before position
// Leaf: ?_M_fill_insert@?$vector@VCParticleEmitterInfo@NParticleEngine@@V?$allocator@VCParticleEmitterInfo@NParticleEngine@@@std@@@std@@QAEXPAVCParticleEmitterInfo@NParticleEngine@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF2010, 318 bytes, thiscall `ret 0Ch`, no EH frame.
// Identity: the vector is CParticleDataBank::ParticleEmitters; resize(n, x) 0x00AF2170 calls this row through the inline insert(end(), n, x). 12-byte element.
// Callees: __uninitialized_copy 0x00AF1C10 (twice), __copy_backward 0x00AF1B30, __uninitialized_fill_n 0x00AF1AA0, fill 0x00AF1C70, _M_insert_overflow 0x00AF1E90;
//   the pointee's virtual Delete (slot 1) from the inline ~CIVCountedPointer of the element copy.
// Class (account C, 2026-12-27): the object of the function 0x00AF16E0 writes this function from the shared STLport vector (stlport/fable_containers.h), so this row
//   includes that file and has no code of its own.
#include "../src/compiled/00/af/NParticleEngineCParticleDataBank_NotifyBankSize_00af16e0.cpp"
