// NParticleEngine::CPSCEmitterGeneric::InterpolateTo(const CPSCBase& to, const float interpolate) -- blend this emitter component towards another: flags / enums and parameter ids switch past the halfway point, every quantised field is blended and rounded, the spline's tension and control points are interpolated
// Leaf: ?InterpolateTo@CPSCEmitterGeneric@NParticleEngine@@UAEXABVCPSCBase@2@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B122C0, 3114 bytes, thiscall, `ret 8`; the CPSCBase::InterpolateTo slot of the vtable (ptr 0x012A0064).
//   FableWin.pdb + Ego_r.pdb.
// Body: in retail's order, EmitterType by GFInterpolateAsFlags, EmitterPosParam by GFInterpolateUpdateParams, DirectionParamName by
//   GFInterpolateVectorParams, NonUniformScalingZ (the unsigned short field) by the unsigned short GFInterpolate, every other bitfield
//   (the one-bit flags included: unsigned long:1, retail blends and rounds them) by the unsigned long GFInterpolate; then, when the emitter
//   has a spline, its tension (float GFInterpolate) and its control points (GFInterpolateArray<C3DVector> over copies of both arrays,
//   zero default) -- the same spline blend as the landed sibling CPSCSplineBase::InterpolateTo 0x00B22310.
// Model: the landed sibling CPSCAttractor::InterpolateTo 0x00B17BD0 (GFDebugPDynamicCast, the shared GFInterpolate overloads).
// Shape: the sibling 0x00B22310's STLport recipe plus FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL and
//   FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: retail's vector<C3DVector>::operator= 0x0075B8D0 calls _M_allocate_and_copy
//   0x0075B800 and __uninitialized_copy 0x006EFDB0 out of line, so the TU's operator= copy is object-equal (276 B) only with both declared.
//   The implicit CArray<C3DVector> copy / assignment wrappers this TU emits (unreached) are object-identical to 0x00B22310's (PK_DEBT).
// Callees: CArray<C3DVector> copy 0x006F0810 / operator= 0x0075B8D0, GFInterpolateArray<C3DVector> 0x00B15BD0, free 0x00BFEA14.
// Retail-asm: 0x00B12368 `fld dword ptr [esp+4]` + 0x00B1236C `fistp dword ptr [esp+8]` (and every other blended field) -- the engine's
//   inline-assembly float-to-long helper GFFloatToLongNear (engine/GFFloatToLongNear.h) inside the shared GFInterpolate overloads; VC7.1
//   C++ `(long)x` calls __ftol2 and /QIfist emits `fistp qword`. This row carries no asm of its own.
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#define FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG
#define FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATEASFLAGS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPSCEMITTERGENERIC_CTOR
#define FABLE_RETAIL_CPSCEMITTERGENERIC_ALLOC
#include "rebuild_abi.h"
#include "engine/CCardinalSpline.h"
#include "engine/CPSCEmitterGeneric.h"
#include "engine/NParticleEngine_ParticleInterpolation.h"
#include "engine/GFDebugPDynamicCast.h"
namespace NParticleEngine {
template <class T> CArray<T> __fastcall GFInterpolateArray(const CArray<T>& a, const CArray<T>& b, float t, const T& defaultValue);   // 0x00B15BD0 (C3DVector)

void CPSCEmitterGeneric::InterpolateTo(const CPSCBase& to, const float interpolate)
{
    const CPSCEmitterGeneric* psc = GFDebugPDynamicCast(&to, static_cast<const CPSCEmitterGeneric*>(0));
    EmitterType = GFInterpolateAsFlags(EmitterType, psc->EmitterType, interpolate);
    EmitterPosParam = GFInterpolateUpdateParams(EmitterPosParam, psc->EmitterPosParam, interpolate);
    EmitterSize = GFInterpolate(EmitterSize, psc->EmitterSize, interpolate);
    Solid = GFInterpolate(Solid, psc->Solid, interpolate);
    RadialBias = GFInterpolate(RadialBias, psc->RadialBias, interpolate);
    UseEmitterLifeSecs = GFInterpolate(UseEmitterLifeSecs, psc->UseEmitterLifeSecs, interpolate);
    EmitterLifeSecs = GFInterpolate(EmitterLifeSecs, psc->EmitterLifeSecs, interpolate);
    EmitterStartTime = GFInterpolate(EmitterStartTime, psc->EmitterStartTime, interpolate);
    UseEmitterTimelineSecs = GFInterpolate(UseEmitterTimelineSecs, psc->UseEmitterTimelineSecs, interpolate);
    EmitterTimelineSecs = GFInterpolate(EmitterTimelineSecs, psc->EmitterTimelineSecs, interpolate);
    NoParticlesToStart = GFInterpolate(NoParticlesToStart, psc->NoParticlesToStart, interpolate);
    NoParticlesToStartRand = GFInterpolate(NoParticlesToStartRand, psc->NoParticlesToStartRand, interpolate);
    ParticlesPerSecond = GFInterpolate(ParticlesPerSecond, psc->ParticlesPerSecond, interpolate);
    OrientationXY = GFInterpolate(OrientationXY, psc->OrientationXY, interpolate);
    OrientationXZ = GFInterpolate(OrientationXZ, psc->OrientationXZ, interpolate);
    OrientationYZ = GFInterpolate(OrientationYZ, psc->OrientationYZ, interpolate);
    NonUniformScalingX = GFInterpolate(NonUniformScalingX, psc->NonUniformScalingX, interpolate);
    NonUniformScalingY = GFInterpolate(NonUniformScalingY, psc->NonUniformScalingY, interpolate);
    NonUniformScalingZ = GFInterpolate(NonUniformScalingZ, psc->NonUniformScalingZ, interpolate);
    MinSpeed = GFInterpolate(MinSpeed, psc->MinSpeed, interpolate);
    MaxSpeed = GFInterpolate(MaxSpeed, psc->MaxSpeed, interpolate);
    UseCustomDirection = GFInterpolate(UseCustomDirection, psc->UseCustomDirection, interpolate);
    UseOutwardDirection = GFInterpolate(UseOutwardDirection, psc->UseOutwardDirection, interpolate);
    UseForwardDirection = GFInterpolate(UseForwardDirection, psc->UseForwardDirection, interpolate);
    UseRandom2DDirection = GFInterpolate(UseRandom2DDirection, psc->UseRandom2DDirection, interpolate);
    UseRandom3DDirection = GFInterpolate(UseRandom3DDirection, psc->UseRandom3DDirection, interpolate);
    UseParamDirection = GFInterpolate(UseParamDirection, psc->UseParamDirection, interpolate);
    OppositeDirection = GFInterpolate(OppositeDirection, psc->OppositeDirection, interpolate);
    DirectionParamName = GFInterpolateVectorParams(DirectionParamName, psc->DirectionParamName, interpolate);
    CustomDirectionX = GFInterpolate(CustomDirectionX, psc->CustomDirectionX, interpolate);
    CustomDirectionY = GFInterpolate(CustomDirectionY, psc->CustomDirectionY, interpolate);
    CustomDirectionZ = GFInterpolate(CustomDirectionZ, psc->CustomDirectionZ, interpolate);
    AngularPerturbationInteger = GFInterpolate(AngularPerturbationInteger, psc->AngularPerturbationInteger, interpolate);
    if (Spline.Get())
        Spline->SetTension(GFInterpolate(Spline->GetTension(), psc->Spline->GetTension(), interpolate));
    if (Spline.Get())
        Spline->SetControlPoints(GFInterpolateArray(Spline->GetControlPoints(), psc->Spline->GetControlPoints(), interpolate, C3DVector(0.0f, 0.0f, 0.0f)));
}
}
