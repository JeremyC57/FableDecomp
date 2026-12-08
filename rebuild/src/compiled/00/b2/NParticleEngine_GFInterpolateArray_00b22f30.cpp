// NParticleEngine::GFInterpolateArray<unsigned long>(const CArray<unsigned long>& from, const CArray<unsigned long>& to, float t, const unsigned long& defaultValue) -- blend two word arrays: the result has round(from.size()*(1-t) + to.size()*t) entries, each the rounded blend of the two arrays' words (the default stands in past either end)
// Leaf: ??$GFInterpolateArray@K@NParticleEngine@@YI?AV?$CArray@K@@ABV1@0MABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B22F30, 340 bytes, __fastcall (hidden result in ecx, from in edx), `ret 0Ch`.
// Identity: Ego_r.pdb + FableWin.pdb ??$GFInterpolateArray@K@NParticleEngine@@YI?AV?$CArray@K@@ABV1@0MABK@Z (FableWin 0x02F60BC0); the
//   one caller is the landed NParticleEngine::CSplinePosParamData::InterpolateTo 0x00B217D0 (declares the same template).
// Shape: FableWin 0x02F60BC0 statement for statement, the text of the landed <C3DVector> instance 0x00B15BD0: the count is
//   GFInterpolate(long, long, float) (?GFInterpolate@NParticleEngine@@YIJJJM@Z), each element GFInterpolate(unsigned long, unsigned long,
//   float) (?..@YIKKKM@Z: `fild` plus the 2^32 fix-up), both inline in retail.
// Retail-asm: 0x00B22F7B `fstp dword ptr [esp+14h]` + 0x00B22F7F `fld` + 0x00B22F83 `fistp dword ptr [esp+30h]` (and 0x00B22FE1 ..
//   0x00B22FE9) -- the engine's inline-asm float-to-long, the shared engine/GFFloatToLongNear.h (VC7.1 `(long)x` calls __ftol2,
//   /QIfist gives fistp qword); this row carries no asm of its own.
// Callees: STLport vector<unsigned long>(size_type) 0x00A96100 (CArray<unsigned long>(n)), malloc 0x00BFEA0E / memmove 0x00BFEAE6 (the
//   inline copy for the by-value return: VC7.1 has no NRVO), free 0x00BFEA14 (the local's storage).
// Header opt-ins: new add-only FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG (engine/NParticleEngine_ParticleInterpolation.h: the
//   unsigned long GFInterpolate overload); existing FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30 (the long overload) and FABLE_RETAIL_CARRAY.
// Grade: RELOCATION_MATCH (b1208 run 20)
#include "fable_compiler.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#define FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "engine/GFFloatToLongNear.h"
#include "engine/NParticleEngine_ParticleInterpolation.h"
namespace NParticleEngine {
template <class T> CArray<T> __fastcall GFInterpolateArray(const CArray<T>& from, const CArray<T>& to, float t, const T& defaultValue)
{
    long fromSize = from.size();
    long toSize = to.size();
    long count = GFInterpolate(fromSize, toSize, t);
    CArray<T> result(count);
    for (long i = 0; i < count; ++i) {
        T a, b;
        if (i >= fromSize) {
            a = defaultValue;
            b = to[i];
        } else if (i >= toSize) {
            a = from[i];
            b = defaultValue;
        } else {
            a = from[i];
            b = to[i];
        }
        result[i] = GFInterpolate(a, b, t);
    }
    return result;
}
template CArray<unsigned long> __fastcall GFInterpolateArray<unsigned long>(const CArray<unsigned long>&, const CArray<unsigned long>&, float, const unsigned long&);
}