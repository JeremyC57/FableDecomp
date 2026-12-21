// CShaderRenderManager::AllocateLights(unsigned long num_lights, unsigned long light_size) -- grow the light table (keeping the existing lights, defaulting new ones) and the per-light entry buffer from the light pool, and size the light-attenuation vector
// Leaf: ?AllocateLights@CShaderRenderManager@@AAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098B420, 446 bytes, thiscall `ret 8`.
// Identity: Ego_r.pdb 0x00AE7900 + FableWin.pdb 0x03038AA0 ?AllocateLights@CShaderRenderManager@@AAEXKK@Z (private, engine/CShaderRenderManager.h).
// Callees: std::vector<CShaderRenderManager::CLightInfo>::vector(size_type) @ 0x0098CCC0 (CArray<CLightInfo>(n), out of line),
//   std::__copy<CLightInfo*, CLightInfo*, int> @ 0x0098C2F0 (both copies), CSimpleMemoryPool::FreeAll @ 0x00A5C720 / Allocate @ 0x00A5C910
//   (AllocateType<T> inline), vector<C4DVector>::erase @ 0x0098CF70 / _M_fill_insert @ 0x0098D360 (resize inline), free @ 0x00BFEA14.
// Body (FableWin.pdb 0x03038AA0, /Od, calls in order): CArray<CLightInfo> old(AllocatedLights); copy(Lights, .., old.begin()); FreeAll;
//   AllocateType<CLightInfo>; copy(old.begin(), old.end(), Lights); fill(.., CLightInfo()); AllocateType<C4DVector>;
//   resize(.., C4DVector(1,1,1,1)); ~CArray. The resized member is retail +0x1A0 = LightAttenuations (Ego_r 0x1AC less 8 before Lights and
//   4 for LightGlobals' 12-byte STLport vector; FableWin resizes its LightAttenuations at +0x1B8). Retail tests AllocatedLights before the
//   first copy and the grow before the fill (no FableWin assert path in release).
// B3 (0x0098CCC0 / AllocateLights family; 0x0098C2F0 carried under A's batch-3 ruling (3)): was a local model (CLight / CLightVector /
//   C4DVectorVector / pool stand-ins with same-TU noinline ctor and __copy bodies) binding ??0CLightVector@@QAE@K@Z, ?LightCopy@@...,
//   ?erase@C4DVectorVector@@... and ?_M_fill_insert@C4DVectorVector@@...; now on engine/CShaderRenderManager.h + stlport/fable_containers.h:
//   vector(size_type) visible but out of line (STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE, so the old-lights start stays in edi and the frame
//   words are reused as retail does), __copy out of line (STLP_COPY_NOINLINE), erase declared only (retail's 0x0098CF70 expands its own
//   C4DVector copy), and the inline CLightInfo / CShaderGenericLight default constructors (new opt-ins). Its pick-any copies of the
//   vector ctor, __copy and resize grade EQ at 0x0098CCC0 / 0x0098C2F0 / 0x0098DA90.
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_FREEALL
#define FABLE_RETAIL_CSHADERGENERICLIGHT_CTOR
#define FABLE_RETAIL_CSHADERRENDERMANAGER_CLIGHTINFO_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::AllocateLights(unsigned long num_lights, unsigned long light_size)
{
    CArray<CLightInfo> old_lights(AllocatedLights);
    if (AllocatedLights > 0)
        std::copy(Lights, Lights + AllocatedLights, old_lights.begin());
    unsigned long old_count = AllocatedLights;
    if (AllocatedLights < num_lights)
        AllocatedLights = num_lights;
    if (AllocatedLightSize < light_size)
        AllocatedLightSize = light_size;
    LightPool.FreeAll();
    Lights = LightPool.AllocateType<CLightInfo>(AllocatedLights);
    std::copy(old_lights.begin(), old_lights.end(), Lights);
    if (num_lights > old_count)
        std::fill(Lights + old_count, Lights + num_lights, CLightInfo());
    LightBuffer = LightPool.AllocateType<C4DVector>(AllocatedLightSize * AllocatedLights);
    LightAttenuations.resize((num_lights + 3) / 4 * 2, C4DVector(1.0f, 1.0f, 1.0f, 1.0f));
}
