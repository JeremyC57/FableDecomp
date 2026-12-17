// NParticleEngine::CPSCEmitterGeneric::WriteBinary(CDataOutputStream&) const -- serialize the generic emitter: its params, the packed bit-field integers/flags, then the optional cardinal spline (tension, point count, points)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B12EF0, 742 bytes (vtable slot 16 of CPSCEmitterGeneric, 0x012A002C).
// Callees (lane names, as in the landed CPSCAttractor/CPSCLight WriteBinary): WriteULong 0x00993EA0 (propagated
//   label "WriteCBYTE"), WriteEBOOL 0x00993E30, WriteFloat 0x00993EE0, Write3DVector 0x00993FD0,
//   vector<C3DVector> copy constructor 0x006F0810 (as declared by the landed CTCShapeManager::InitialiseFrom
//   0x00762AB0), free 0x00BFEA14 (the copy's storage).
// Layout: PDB (Ego_r) CPSCEmitterGeneric names/types; retail offsets equal the PDB: Spline (CCountedPointer) +0x18,
//   EmitterPosParam/DirectionParamName +0x20/+0x24, unsigned long bit-field words +0x30..+0x44, the unsigned short
//   NonUniformScalingZ:11 at +0x48. CCardinalSpline: retail CArray<C3DVector> is 12 bytes (begin/end/capacity, the
//   PDB says 16), so Tension sits at +0x0c (retail reads [Data+0xc]).
// Shape: the copy constructor needs a same-TU auto_inline(off) stand-in (VC7.1 then keeps the copy's _M_start in ebp
//   across the loop and the free); one stream call per member; the spline flag is a named bool (kept in bl, stored to the dead argument slot
//   for the push); the points are written from a local copy of the control-point vector over the count read first.
// Leaf: ?WriteBinary@CPSCEmitterGeneric@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z
// P4A_R11B5: the PDB's const virtual with a stream reference (Ego_r + FableWin ?WriteBinary@CPSCEmitterGeneric@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z; R11b + R11c: vftable 0x012A002C slot 16,
//   common base NParticleEngine::CPSCBase slot 16 = _purecall, sibling anchor 0x00AFEE00 ?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z); was the stand-in QAEXPAV. The 12-byte
//   CPSCBase block is a polymorphic local base (retail's vptr at +0x00).
#include "engine/CDataOutputStream.h"
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
#include "engine/C3DVector.h"
struct CPointVector {
    C3DVector* _M_start; C3DVector* _M_finish; C3DVector* _M_end_of_storage;
    CPointVector(const CPointVector& other);            // 0x006F0810
    ~CPointVector() { if (_M_start) free(_M_start); }
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    C3DVector& operator[](unsigned long i) { return _M_start[i]; }
};
class CCardinalSpline { public:
    CPointVector ControlPoints;                         // +0x00 (12 bytes in retail)
    float Tension;                                      // +0x0c
    bool EndPointsConnected;                            // +0x10
};
struct CCountedPointerInfo;
#include "engine/CCountedPointer.h"
#pragma auto_inline(off)
CPointVector::CPointVector(const CPointVector& other)   // same-TU stand-in for 0x006F0810: reads the source, writes only *this
{
    _M_start = other._M_start; _M_finish = other._M_finish; _M_end_of_storage = other._M_end_of_storage;
}
#pragma auto_inline(on)
namespace NParticleEngine {
struct CParticleUpdateParamDesc { unsigned long Param; unsigned long Name; unsigned long Type; };
struct CPSCBase_00b12ef0 {                       // CPSCBase block (vptr, ParticleSystem, flags), 12 bytes
    virtual ~CPSCBase_00b12ef0();
    unsigned char _pad04[8];
};
class CPSCEmitterGeneric : public CPSCBase_00b12ef0 { public:
    CParticleUpdateParamDesc EmitterPosParamDesc;       // +0x0c
    CCountedPointer<CCardinalSpline> Spline;            // +0x18
    unsigned long EmitterPosParam;                      // +0x20
    unsigned long DirectionParamName;                   // +0x24
    long LifeTimer;                                     // +0x28
    float NextGenerateTime;                             // +0x2c
    unsigned long NoParticlesToStart : 10;              // +0x30
    unsigned long NoParticlesToStartRand : 10;
    unsigned long EmitterType : 2;
    unsigned long Solid : 1;
    unsigned long UseEmitterLifeSecs : 1;
    unsigned long UseEmitterTimelineSecs : 1;
    unsigned long OrientationXY : 1;
    unsigned long OrientationXZ : 1;
    unsigned long OrientationYZ : 1;
    unsigned long UseCustomDirection : 1;
    unsigned long UseOutwardDirection : 1;
    unsigned long UseParamDirection : 1;
    unsigned long OppositeDirection : 1;
    unsigned long AngularPerturbationInteger : 10;      // +0x34
    unsigned long CustomDirectionX : 8;
    unsigned long ParticlesPerSecond : 14;
    unsigned long EmitterSize : 10;                     // +0x38
    unsigned long RadialBias : 10;
    unsigned long MinSpeed : 10;
    unsigned long UseForwardDirection : 1;
    unsigned long UseRandom2DDirection : 1;
    unsigned long CustomDirectionY : 8;                 // +0x3c
    unsigned long CustomDirectionZ : 8;
    unsigned long EmitterTimelineSecs : 15;
    unsigned long UseRandom3DDirection : 1;
    unsigned long EmitterLifeSecs : 15;                 // +0x40
    unsigned long EmitterStartTime : 15;
    unsigned long MaxSpeed : 10;                        // +0x44
    unsigned long NonUniformScalingX : 11;
    unsigned long NonUniformScalingY : 11;
    unsigned short NonUniformScalingZ : 11;             // +0x48
    unsigned long StartedTimer : 1;                     // +0x4c
    unsigned long FinishedGenerating : 1;
    virtual void WriteBinary(CDataOutputStream& destination) const;
};
void CPSCEmitterGeneric::WriteBinary(CDataOutputStream& destination) const
{
    CDataOutputStream* out = &destination;
    out->WriteULONG(EmitterPosParam);
    out->WriteULONG(DirectionParamName);
    out->WriteULONG(NoParticlesToStart);
    out->WriteULONG(NoParticlesToStartRand);
    out->WriteULONG(EmitterType);
    out->WriteEBOOL(Solid);
    out->WriteEBOOL(UseEmitterLifeSecs);
    out->WriteEBOOL(UseEmitterTimelineSecs);
    out->WriteEBOOL(OrientationXY);
    out->WriteEBOOL(OrientationXZ);
    out->WriteEBOOL(OrientationYZ);
    out->WriteEBOOL(UseCustomDirection);
    out->WriteEBOOL(UseOutwardDirection);
    out->WriteEBOOL(UseParamDirection);
    out->WriteEBOOL(OppositeDirection);
    out->WriteULONG(AngularPerturbationInteger);
    out->WriteULONG(CustomDirectionX);
    out->WriteULONG(ParticlesPerSecond);
    out->WriteULONG(EmitterSize);
    out->WriteULONG(RadialBias);
    out->WriteULONG(MinSpeed);
    out->WriteEBOOL(UseForwardDirection);
    out->WriteEBOOL(UseRandom2DDirection);
    out->WriteULONG(CustomDirectionY);
    out->WriteULONG(CustomDirectionZ);
    out->WriteULONG(EmitterTimelineSecs);
    out->WriteEBOOL(UseRandom3DDirection);
    out->WriteULONG(EmitterLifeSecs);
    out->WriteULONG(EmitterStartTime);
    out->WriteULONG(MaxSpeed);
    out->WriteULONG(NonUniformScalingX);
    out->WriteULONG(NonUniformScalingY);
    out->WriteULONG(NonUniformScalingZ);
    bool hasSpline = Spline.Data != 0;
    out->WriteEBOOL(hasSpline);
    if (hasSpline) {
        out->WriteFloat(Spline->Tension);
        unsigned long count = Spline->ControlPoints.size();
        out->WriteULONG(count);
        CPointVector points(Spline->ControlPoints);
        for (unsigned long i = 0; i < count; ++i)
            out->Write3DVector(points._M_start[i]);
    }
}
}