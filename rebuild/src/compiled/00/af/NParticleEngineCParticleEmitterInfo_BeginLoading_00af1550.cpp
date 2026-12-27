// NParticleEngine::CParticleEmitterInfo::BeginLoading() -- when the record has no emitter data yet: create it and start loading its file
// Leaf: ?BeginLoading@CParticleEmitterInfo@NParticleEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1550, 94 bytes, the function after GetEmitterTemplate 0x00AF1480.
// Callees: operator new 0x00BFEA1A (0x30 bytes), CResource::CResource 0x009FBEC0 (the constructor of CEmitterData stands in place),
//          the old data's virtual slot 1, CEmitterData::BeginLoading 0x00AF1360 (reached by a jump at the end).
// New row (account C, 2026-12-27): the object of the function 0x00AF1480 writes this function, so this row
//   includes that file and has no code of its own.
#include "../src/compiled/00/af/NParticleEngineCParticleEmitterInfo_GetEmitterTemplate_00af1480.cpp"
