// std::__copy<CShaderRenderManager::CLightInfo*, CShaderRenderManager::CLightInfo*, int>(first, last, result, random_access_iterator_tag, int*) -- counted forward copy of 56-byte light infos, returns the advanced result
// Leaf: ??$__copy@PAVCLightInfo@CShaderRenderManager@@PAV12@H@std@@YIPAVCLightInfo@CShaderRenderManager@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098C2F0, 72 bytes, __fastcall (first ecx, last edx, result + tag + distance pointer on the stack, `ret 0Ch`).
// Identity (B3, carried under A's batch-3 ruling (3)): retail's only caller is CShaderRenderManager::AllocateLights 0x0098B420 (Ego_r +
//   FableWin name), whose two copies are FableWin's copy(Lights, .., old.begin()) and copy(old.begin(), old.end(), Lights): with the
//   STLport vector both are CLightInfo* -> CLightInfo* ranges, and /OPT:NOICF keeps one body per instance, so both calls (0x0098B45A,
//   0x0098B4D5) are this <CLightInfo*, CLightInfo*, int> instance (STLport 4.6 _algobase.h random-access __copy, ptrdiff_t distance).
//   The PDBs are Dinkumware (no __copy): descriptive one-source:caller-binding. Was ?Copy_SElement56_0098c2f0@@... over a local 56-byte POD.
// Body: explicit instantiation of fable_containers.h's random-access __copy, kept out of line (STLP_COPY_NOINLINE), on the shared
//   CShaderRenderManager::CLightInfo (the binder's define set).
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CSHADERGENERICLIGHT_CTOR
#define FABLE_RETAIL_CSHADERRENDERMANAGER_CLIGHTINFO_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

template CShaderRenderManager::CLightInfo* __fastcall std::__copy(CShaderRenderManager::CLightInfo*, CShaderRenderManager::CLightInfo*,
    CShaderRenderManager::CLightInfo*, const std::random_access_iterator_tag&, int*);
