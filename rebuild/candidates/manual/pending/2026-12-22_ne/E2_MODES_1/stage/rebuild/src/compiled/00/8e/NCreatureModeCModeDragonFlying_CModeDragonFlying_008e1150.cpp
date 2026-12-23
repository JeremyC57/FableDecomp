// NCreatureMode::CModeDragonFlying::CModeDragonFlying(CThing& thing, std::vector<C3DVector>& points, const C3DVector& position, float speed, CCountedPointer<CCreatureActionBase> endAction) -- the dragon's flight mode: an empty cardinal flight spline (tension 0.5), the "FLYING" group filter, speed and the end action; the spline gets the current position followed by every flight point, the destination is the last point
// Leaf: ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@ABVC3DVector@@MV?$CCountedPointer@VCCreatureActionBase@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E1150, 548 bytes (`ret 18h`). Vtable 0x0126868C (NCreatureMode::CModeDragonFlying);
//   the inline CModeDragonFlyingBase vtable store (0x01268658) is dead and dropped.
// Callees: CModeBase::CModeBase 0x0073EAC0, CCharString(const char*, long) 0x0099EBF0 / CCharString() 0x0099E4B0 /
//   operator= 0x0099EFB0 / ~CCharString 0x0099EAE0, CRC Calc 0x004014A0 (__fastcall), vector<C3DVector>::resize(n, const T&)
//   0x0075C040 (catalog label "vector<CBrainBehaviour>::resize" is propagated), operator delete 0x00BFE9BC.
// Layout (retail = Ego_r.pdb minus the 4 bytes of the STLport vector): CModeBase 0x1c; CModeDragonFlyingBase FlightSpline
//   (CCardinalSpline: ControlPoints +0x1c, Tension +0x28, EndPointsConnected +0x2c), SplinePercentageComplete +0x30,
//   LegAnimAlpha +0x34; Filter +0x38, Destination +0x44, StartPos +0x50, PreviousPos +0x5c, DistanceToTravel +0x68, Speed +0x6c,
//   StartSpeed +0x70, MovementDuringAnimationLoop +0x74, Acceleration +0x78, AnimLength +0x7c, PEndAction +0x80,
//   NumAnimLoops +0x88, NumAnimLoopsToDo +0x8c, FirstFrame +0x90, UsePreviousPos +0x91. The filter model is the landed
//   CModeSummonerLightningOrb ctor 0x008CC180.
// Shared headers (editor ED2, 2026-12-23): CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // resize(n, value) 0x0075C040 is called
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
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/C3DVector.h"
class CCreatureActionBase;
class CCardinalSpline { public:
    std::vector<C3DVector> ControlPoints;  // +0x00
    float           Tension;               // +0x0c
    bool            EndPointsConnected;    // +0x10
    CCardinalSpline() : Tension(0.5f), EndPointsConnected(false) { }
};
typedef CTCCreatureModeManager::CModeBase CModeBase;

namespace NCreatureMode {
struct CModeDragonFlyingBase : CModeBase { // vtable 0x01268658
    CCardinalSpline FlightSpline;          // +0x1c
    float SplinePercentageComplete;        // +0x30
    float LegAnimAlpha;                    // +0x34
public:
    // slot 0: the implicit destructor, 0x00743780
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D70A0
public:

    CModeDragonFlyingBase(CThing& thing) : CModeBase(thing) { }
};
struct CModeDragonFlying : CModeDragonFlyingBase {   // vtable 0x0126868C
    CAnimFilterOfGroup Filter;             // +0x38
    C3DVector Destination;                 // +0x44
    C3DVector StartPos;                    // +0x50
    C3DVector PreviousPos;                 // +0x5c
    float DistanceToTravel;                // +0x68
    float Speed;                           // +0x6c
    float StartSpeed;                      // +0x70
    float MovementDuringAnimationLoop;     // +0x74
    float Acceleration;                    // +0x78
    float AnimLength;                      // +0x7c
    CCountedPointer<CCreatureActionBase> PEndAction;   // +0x80
    long NumAnimLoops;                     // +0x88
    long NumAnimLoopsToDo;                 // +0x8c
    bool FirstFrame;                       // +0x90
    bool UsePreviousPos;                   // +0x91
public:
    virtual ~CModeDragonFlying();                                                              // slot 0  0x00743880, calls 0x00743000
    virtual unsigned long GetType() const;                                                     // slot 1  0x00743860
    virtual void FrameUpdate();                                                                // slot 3  0x008DBC80
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00743870
    virtual void OnActivate();                                                                 // slot 5  0x008DBB30
    virtual void OnDeactivate();                                                               // slot 6  0x008DC590
public:

    CModeDragonFlying(CThing& thing, std::vector<C3DVector>& points, const C3DVector& position, float speed,
                      CCountedPointer<CCreatureActionBase> endAction);
};

CModeDragonFlying::CModeDragonFlying(CThing& thing, std::vector<C3DVector>& points, const C3DVector& position, float speed,
                                     CCountedPointer<CCreatureActionBase> endAction)
    : CModeDragonFlyingBase(thing)
    , Filter("FLYING")
    , Speed(speed)
{
    PEndAction = endAction;
    StartPos = points[0];
    Destination = points[points.size() - 1];
    FlightSpline.ControlPoints.resize(points.size() + 1, C3DVector());
    NumAnimLoopsToDo = points.size() - 1;
    FlightSpline.ControlPoints[0] = position;
    UsePreviousPos = true;
    for (unsigned long i = 0; i < points.size(); ++i)
        FlightSpline.ControlPoints[i + 1] = points[i];
    SplinePercentageComplete = 0;
    NumAnimLoops = 0;
}
}
