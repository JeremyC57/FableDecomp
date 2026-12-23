// NCreatureMode::CModeDragonStrafe::CModeDragonStrafe(CThing*, float, float, float, float) -- CModeDragonFlyingBase (empty flight spline, tension 0.5), the "STRAFE" group filter, strafe timing converted from seconds to frames
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the spline's CArray modelled with the STLport alloc-proxy end-of-storage member: the `push -1` of the filter name lands after the three zero stores as in retail
// Leaf: ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@MMMM@Z
// Respell (editor ED2, 2026-12-23): was ...@PAVCThing@@MMMM@Z (CThing*); Ego_r 0x00820A50 and FableWin 0x02868990 have CThing&. Same bytes.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DDFB0, 200 bytes (`ret 14h`). Vtable 0x012686C8 (NCreatureMode::CModeDragonStrafe).
// Callees: CModeBase::CModeBase(CThing*) 0x0073EAC0; CCharString(const char*, long) 0x0099EBF0, CCharString() 0x0099E4B0,
// operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0; __ftol2 0x00BFEA70 (x3).
// Globals: the frames-per-second long 0x01375550 (`fild`).
// Layout (retail; PDB CModeDragonStrafe 0x5C sits 4 bytes higher because retail CArray is 0x0c): CModeBase 0x1c,
// CModeDragonFlyingBase: FlightSpline +0x1c (CArray control points +0x1c, Tension +0x28, EndPointsConnected +0x2c),
// SplinePercentageComplete +0x30, LegAnimAlpha +0x34; then Filter +0x38, Timer +0x44, BurninateStartTime +0x48,
// BurninateDuration +0x4c, Burninated +0x50, Speed +0x54.
// Shape: CModeDragonFlyingBase has an inline ctor (only the derived vptr is stored);
// the spline's inline ctor gives the three zero words from ebx, the 0.5 tension and the bool before the filter;
// the frame counts are body assignments (`fild fps ; fmul [arg]`), BurninateStartTime re-reading Timer.
// Shared headers (editor ED2, 2026-12-23): CModeDragonFlyingBase, CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

namespace NCreatureMode {

struct CModeDragonStrafe : CModeDragonFlyingBase {   // vtable 0x012686C8
    CAnimFilterOfGroup Filter;               // +0x38
    long               Timer;                // +0x44
    long               BurninateStartTime;   // +0x48
    long               BurninateDuration;    // +0x4c
    bool               Burninated;           // +0x50
    float              Speed;                // +0x54
public:
    // slot 0: the implicit destructor, 0x00743960
    virtual unsigned long GetType() const;                                                     // slot 1  0x00743940
    virtual void FrameUpdate();                                                                // slot 3  0x008E07F0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00743950
    virtual void OnActivate();                                                                 // slot 5  0x008DC600
    virtual void OnDeactivate();                                                               // slot 6  0x008DC660
public:

    CModeDragonStrafe(CThing& thing, float duration, float speed, float burninateBeforeEnd, float burninateDuration);
};

CModeDragonStrafe::CModeDragonStrafe(CThing& thing, float duration, float speed, float burninateBeforeEnd, float burninateDuration)
    : CModeDragonFlyingBase(thing)
    , Filter("STRAFE")
{
    Speed = speed;
    Timer = (long)(duration * CMainGameComponent::GetConstantFPS());
    Burninated = false;
    BurninateStartTime = (long)(Timer - burninateBeforeEnd * CMainGameComponent::GetConstantFPS());
    BurninateDuration = (long)burninateDuration;
}

}
