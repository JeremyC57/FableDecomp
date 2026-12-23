// CTCNymph::CTCNymph(CThing* thing) -- CTCBase(thing), own vtable, null def, an empty flight spline (tension 0.5), null effect/old-effect/target pointers
// NF83 (round 7, q11021 / q11022 binder): the local CBaseIntelligentPointer-derived vtable stand-in(s) replaced by the shared
//   engine/CIntelligentPointer.h CIntelligentPointer<CThing> / <CThingCreatureBase> (vtables ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C,
//   ??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@ 0x0123E7D8).
// Leaf: ??0CTCNymph@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCNymph@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E3325, length 97 bytes (`ret 4`; size TU, odd start). Vtable 0x01242AD4 (CTCNymph).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (catalog "CEngineSubPrimitive2DClockSprite" is propagated),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x3: CIntelligentPointer<CThing> vtable 0x01238C6C twice,
// CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8).
// Layout (retail, local model; PDB CTCNymph is 0x74, retail 0x70 because the retail CArray inside CCardinalSpline is 0x0C):
// PDef +0x0C, PointToFlyAround +0x10, EffectHeightOffset +0x1C, InitialPos +0x20, FlightSpline +0x2C (ControlPoints +0x2C,
// Tension +0x38, EndPointsConnected +0x3C), FlyingAround +0x40, PEffect +0x41 and POldEffect +0x49 (intelligent pointers at odd
// offsets: the pointer class is byte-aligned, so it is declared under pack(1)), LastTargetTick +0x54, CanAttack.. +0x58, FadeCounter
// +0x60, TotalFadeTime +0x64, PTarget +0x68.
// Shape: `#pragma optimize("s", on)` (`push [esp+10h]`, the CThing vtable held in ebx); the spline's inline ctor zeroes its
// array (ControlPoints is an STLport vector<C3DVector>, as in the landed CTCCreatureFlyInCircles ctor 0x007DDF90) and sets Tension 0.5f
// and EndPointsConnected false; the plain scalars are left uninitialised. The end-of-storage word is modelled
// like STLport's _STLP_alloc_proxy (an allocator base + the word): that places `lea edi,[esi+41h] ; mov ecx,edi` after the third
// array zero as retail (plain three-word init puts it right after the PDef zero).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CThingCreatureBase;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
#include "engine/C3DVector.h"
class CCharString; enum ETCInterfaceType;
template <class T> struct CAllocator { CAllocator() { } };
template <class T> struct CAllocProxy : CAllocator<T> {
    long m_capacity;
    CAllocProxy(const CAllocator<T>& a, long c) : CAllocator<T>(a), m_capacity(c) { }
};
#include "engine/CArray.h"
class CCardinalSpline { public:                            // retail 0x14
    CArray<C3DVector> ControlPoints;                // +0
    float             Tension;                      // +0xc
    bool              EndPointsConnected;           // +0x10
    CCardinalSpline() : Tension(0.5f), EndPointsConnected(false) { }
};
class CNymphDef;
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CTCNymph : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
 public:                         // vtable 0x01242AD4
    CDefPointer<const CNymphDef> PDef;              // +0x0c
    C3DVector PointToFlyAround;                     // +0x10
    float EffectHeightOffset;                       // +0x1c
    C3DVector InitialPos;                           // +0x20
    CCardinalSpline FlightSpline;                   // +0x2c
    bool FlyingAround;                              // +0x40
    CIntelligentPointer<CThing> PEffect;               // +0x41
    CIntelligentPointer<CThing> POldEffect;            // +0x49
    unsigned long LastTargetTick;                   // +0x54
    bool CanAttack;                                 // +0x58
    bool ReadyToAttack;                             // +0x59
    bool ReadyToSummon;                             // +0x5a
    bool HasBeenInLimbo;                            // +0x5b
    bool HasSpline;                                 // +0x5c
    bool BeenHit;                                   // +0x5d
    long FadeCounter;                               // +0x60
    long TotalFadeTime;                             // +0x64
    CIntelligentPointer<CThingCreatureBase> PTarget;            // +0x68
    CTCNymph(CThing& thing);
};

CTCNymph::CTCNymph(CThing& thing)
    : CTCBase(thing)
{
}