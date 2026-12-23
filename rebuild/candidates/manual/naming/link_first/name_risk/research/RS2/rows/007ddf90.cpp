// CTCCreatureFlyInCircles::CTCCreatureFlyInCircles(CThing* parent) -- circling-flight component: the creature is the parent, two null intelligent pointers, an empty swoop spline (tension 0.5) sized to three control points, speed 3, fly mode 1, active
// Leaf: ??0CTCCreatureFlyInCircles@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureFlyInCircles@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DDF90, length 156 bytes (+ int3 padding). Vtable 0x0126FB04.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (twice: then the
// CIntelligentPointer<CThing> vtable 0x01238C6C and the CIntelligentPointer<const CThingCreatureBase> vtable 0x0125AAEC),
// vector<C3DVector>::resize(size_type, const C3DVector&) @ 0x0075C040 (the manifest's "vector<CBrainBehaviour>::resize" is a
// byte twin over the same 12-byte element).
// Layout: Ego_r.pdb CTCCreatureFlyInCircles is `#pragma pack(1)`-like (PBurninationEffect at the unaligned +0x3B): Creature +0xC,
// Centre +0x10 (unset), Speed +0x1C, DeltaSpeed +0x20, SpeedChangeTicks +0x24, CurrentRadius +0x28, DeltaRadius +0x2C,
// RadiusChangeTicks +0x30, Mode +0x34, Transitioning +0x38, ModeChangeQueued +0x39, Active +0x3A, PBurninationEffect +0x3B,
// HasBeenHit +0x43, PSwoopTarget +0x44, SwoopSpline +0x4C (retail CCardinalSpline 0x14: vector, Tension +0xC,
// EndPointsConnected +0x10), SwoopTargOffset +0x60, SwoopProgress +0x6C, SwoopDelta +0x70, LastExplodeTick +0x74.
// Shape: Creature is the only initialiser read from the base (stored before the vtable store); the spline's inline ctor zeroes
// the vector, clears the flag and sets the tension; the scalars are body assignments in retail store order, the tension is set
// once more, then the control points are resized with a default C3DVector temporary (the uninitialised 12-byte frame).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CThingCreatureBase;
#include "engine/C3DVector.h"
class CCharString; enum ETCInterfaceType;
template <class T> struct SRetailAllocProxy {   // STLport _STLP_alloc_proxy: the end-of-storage pointer
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
struct CVector3D {                              // STLport vector<C3DVector> (12 bytes)
    C3DVector* _M_start;
    C3DVector* _M_finish;
    SRetailAllocProxy<C3DVector> _M_end_of_storage;
    CVector3D() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    void resize(unsigned int newSize, const C3DVector& value = C3DVector());   // 0x0075C040
};
class CCardinalSpline { public:                        // retail 0x14 bytes
    CVector3D ControlPoints;                    // +0x00
    float     Tension;                          // +0x0c
    bool      EndPointsConnected;               // +0x10
    CCardinalSpline() : EndPointsConnected(false) { Tension = 0.5f; }
};
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CIntelligentPointerThing : CBaseIntelligentPointer {                 // vtable 0x01238C6C
    virtual void v01();
    CIntelligentPointerThing() {}
};
struct CIntelligentPointerConstCreature : CBaseIntelligentPointer {         // vtable 0x0125AAEC
    virtual void v01();
    CIntelligentPointerConstCreature() {}
};
struct CTCCreatureFlyInCircles : CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;

    CThingCreatureBase* Creature;               // +0x0c
    C3DVector Centre;                           // +0x10
    float Speed;                                // +0x1c
    float DeltaSpeed;                           // +0x20
    long  SpeedChangeTicks;                     // +0x24
    float CurrentRadius;                        // +0x28
    float DeltaRadius;                          // +0x2c
    long  RadiusChangeTicks;                    // +0x30
    long  Mode;                                 // +0x34 EFlyMode
    bool  Transitioning;                        // +0x38
    bool  ModeChangeQueued;                     // +0x39
    bool  Active;                               // +0x3a
    CIntelligentPointerThing PBurninationEffect;            // +0x3b
    bool  HasBeenHit;                           // +0x43
    CIntelligentPointerConstCreature PSwoopTarget;          // +0x44
    CCardinalSpline SwoopSpline;                // +0x4c
    C3DVector SwoopTargOffset;                  // +0x60
    float SwoopProgress;                        // +0x6c
    float SwoopDelta;                           // +0x70
    long  LastExplodeTick;                      // +0x74
    CTCCreatureFlyInCircles(CThing& parent);
};
#pragma pack(pop)

CTCCreatureFlyInCircles::CTCCreatureFlyInCircles(CThing& parent)
    : CTCBase(parent)
    , Creature((CThingCreatureBase*)ParentThing)
{
    Active = true;
    Mode = 1;
    Transitioning = false;
    ModeChangeQueued = false;
    HasBeenHit = false;
    CurrentRadius = 0.0f;
    DeltaRadius = 0.0f;
    RadiusChangeTicks = 0;
    Speed = 3.0f;
    DeltaSpeed = 0.0f;
    SpeedChangeTicks = 0;
    LastExplodeTick = 0;
    SwoopSpline.Tension = 0.5f;
    SwoopSpline.ControlPoints.resize(3);
}