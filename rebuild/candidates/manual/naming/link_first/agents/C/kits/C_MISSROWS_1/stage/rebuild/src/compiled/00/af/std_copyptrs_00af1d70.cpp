// std::__copy_ptrs(first, last, result, __false_type), of CParticleEmitterInfo -- copy records whose assignment is not a plain copy of bytes: the counted loop std::__copy does it
// Leaf: ??$__copy_ptrs@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF1D70, 20 bytes; nothing in Fable.exe refers to it.
// Name: STLport 4.6 stl/_algobase.h; no PDB has it, because the PDBs are of programs with another STL library.
// Callee: std::__copy 0x00AF1CE0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "engine/NParticleEngine_CParticleDataBank.h"

template NParticleEngine::CParticleEmitterInfo* __fastcall std::__copy_ptrs(NParticleEngine::CParticleEmitterInfo*, NParticleEngine::CParticleEmitterInfo*, NParticleEngine::CParticleEmitterInfo*, const std::__false_type&);
