// CGameCameraManager::UpdateTransitions() -- pick the next camera mode (pending script, requested manual mode, or the first camera point's mode).
// Inline-budget: FABLE_FORCEINLINE (__forceinline under _MSC_VER, plain inline elsewhere) on the twelve row-local transition helpers
//   IsSwitchingInto<X> / SwitchInto<X> (owner decision 2026-11-08, preference 3). Retail expands all of them, even at the coldest sites
//   (SwitchIntoGeneralCase, optimised size above 220, at 0x0069A743..0x0069A81D), yet calls the CCountedPointer<CBase> copy ctor
//   out of line (0x0056C050) at the one cold site of the function's own body (0x0069A838) while expanding it at 0x0069A356: plain
//   `inline` with stock flags calls every SwitchInto (DIFFER 258v1452); /d2inlT150 (the 0x00699E60 TU flag) expands only the
//   scripted one (402v1452); /d2inlS230+ expands all helpers but also the copy at 0x0069A838 (1434v1452; S sweep 20..1000 measured:
//   GC needs S >= 230, the copy is expanded at every S above the default). FableWin.pdb marks every helper `inline` (S_FRAMEPROC);
//   0x00699E60 needed /d2inlT150 for the same SwitchIntoScriptedControl expansion, consistent with a forced inline in the original.
// What: start a pending scripted camera; else, with no camera script running, switch to a requested
//   manual mode, or (camera under automatic control and a new automatic mode flagged) to the mode of the first available camera point,
//   or back to the pushed manual mode when there is none.
// Leaf: ?UpdateTransitions@CGameCameraManager@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069A2A0, 1452 bytes, thiscall, `ret`.
// Identity: Ego_r.pdb 0x006C1560 / FableWin.pdb 0x021FE250 (private). Landed callers bind stand-ins: 0x0069A990 ResetCamera
//   `RefreshMode`, 0x0069B790 Update `UpdateMode` (NAME_FIXES.tsv).
// Shape: FableWin 0x021FE250 statement for statement (the GFOutputDebugString lines are debug-only); helper bodies from FableWin
//   0x02201460 / 0x022018C0 / 0x02200BF0 / 0x02201060 / 0x022003E0 / 0x02200850 / 0x021FE5E0 / 0x021FEA50 / 0x021FF0C0 / 0x021FF530 /
//   0x022002C0 / 0x022002F0 with their FableWin.pdb locals (cam_pt, tc_cam_pt / ptc_cam_pt, fixed_dolly, track, dead, gen_case); the
//   asserts are debug-only. SwitchIntoScriptedControl is the landed 0x00699E60 text; SwitchIntoGeneralCase and the general-case
//   getters are the landed 0x0069E2E0 text. IsCameraAutoControl is out of line in retail at 0x006976A0 (FableWin: not marked inline);
//   FableWin 0x021F6350 returns false or true on two branches, so it is spelled as the ternary, which VC7.1 compiles to retail's 12
//   bytes (`return !UsingCameraManually` compiles to a 14-byte copy that widens through eax first).
// Copies: retail keeps an out-of-line copy of every helper this TU emits, byte- and call-target-equal to ours: IsSwitchingInto Dead /
//   GeneralCase / TrackMode / FixedDollyMode / FixedPointMode 0x0069D650 / 0x0069D6C0 / 0x0069D730 / 0x0069D7A0 / 0x0069D810,
//   SwitchInto Dead / GeneralCase / ScriptedControl / TrackMode / FixedDollyMode / FixedPointMode 0x0069E210 / 0x0069E2E0 / 0x0069E3D0 /
//   0x0069E460 / 0x0069E500 / 0x0069E5D0, ctors 0x0056E210 / 0x0069DEE0 / 0x0069E070, ??1/??_G CCameraPointModeBase 0x0056E2D0 /
//   0x0056E2F0 (its destructor is the inline empty one of the landed 0x0056E2F0 model), ??_G CFixedDolly 0x0069DF50 (inline empty
//   ~CFixedDolly) and CDead 0x0069E730.
// Classes: NCameraModes::CCameraPointModeBase / CSnapToPoint / CFixedDolly / CTrack / CDead have no shared header (members and
//   ctor parameter names from FableWin.pdb types / Ego_d; sizes from retail's `new`: 0xC0 / 0xD0 / 0xCC / 0xCC / 0xC0; virtual slots
//   mirror retail vtables 0x0124DDDC / 0x0125C48C / 0x0125C5F4 over the CYLINDER CBase, whose 24 slots are in retail order).
// Debt (R3, EXTRA_RULES 2026-11-27 step 3; coordinator 2026-12-08): IsCameraAutoControl (retail 0x006976A0, no row yet), GetFOV and the
//   five general-case getters are strong definitions here (all EQ); the landed 0x0069E2E0 defines the getters and SwitchIntoGeneralCase
//   strongly too (here a FABLE_FORCEINLINE COMDAT). Resolved by a unit with 0x0069E2E0 or by moving the getters to the shared header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTEDCONTROL_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_CONSTRUCT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptedControl.h"
#include "engine/NCameraModes_CStringAndCage.h"
#include "engine/CTCCameraPointGeneralCase.h"

namespace NShape { class CTrack; }
namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8

namespace NCameraModes {
class CCameraPointModeBase : public CBase {
protected:
    CCameraPointModeBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CBase(cam_man, cam_mode_def), PCameraPoint(&cam_pt) { }
    virtual ~CCameraPointModeBase() {}
public:
    virtual void Update();                                               //  1 0x0084FDC0
    virtual bool IsUseRightStickLookAround() const;                      //  4 0x0056E260
    virtual float GetDefaultFOV() const;                                 // 18 0x0056E270
    virtual void OnInit();                                               // 21 0x0084FEA0
    virtual void OnDie();                                                // 22 0x0084FDB0
    virtual void OnInitLeaf();                                           // 24 0x0056E280
    virtual void OnDieLeaf();                                            // 25 0x0056E290
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode();          // 26 0x0084FF90
    virtual void UpdateDesiredPos(C3DVector& pos) = 0;                   // 27
    virtual bool IsTrackObservedThing() const;                           // 28 0x0056E2A0
    virtual C3DVector GetLookDirection() const;                          // 29 0x0056E2B0
protected:
    CIntelligentPointer<const CThing> PCameraPoint;                      // +0xa4
    C3DVector Pos;                                                       // +0xac
    float FOV;                                                           // +0xb8
    bool CutInto;                                                        // +0xbc
    bool CutOutOf;                                                       // +0xbd
};
class CSnapToPoint : public CCameraPointModeBase {
public:
    CSnapToPoint(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt);   // 0x0056E330
    virtual EMode GetModeType() const;
    virtual void OnDieLeaf();
    virtual void UpdateDesiredPos(C3DVector& pos);
    virtual bool IsTrackObservedThing() const;
    virtual C3DVector GetLookDirection() const;
private:
    bool TrackThing;                                                     // +0xc0
    C3DVector LookDirection;                                             // +0xc4
};
class CFixedDolly : public CCameraPointModeBase {
public:
    CFixedDolly(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CCameraPointModeBase(cam_man, cam_mode_def, cam_pt) { }
    virtual ~CFixedDolly() {}
    virtual EMode GetModeType() const;                                   //  2 0x0069DF30
    virtual void OnInitLeaf();                                           // 24 0x0087B6F0
    virtual void OnDieLeaf();                                            // 25 0x0069DF40
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode();          // 26 0x0087B770
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x0087B690
private:
    C3DVector DollyVector;                                               // +0xc0
};
class CTrack : public CCameraPointModeBase {
public:
    CTrack(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt);   // 0x0069DF80
    virtual EMode GetModeType() const;
    virtual void UpdateDesiredPos(C3DVector& pos);
private:
    const NShape::CTrack* PTrack;                                        // +0xc0
    float CurrentFractionAlongTrack;                                     // +0xc4
    bool ZTargeting;                                                     // +0xc8
};
class CDead : public CCameraPointModeBase {
public:
    CDead(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CCameraPointModeBase(cam_man, cam_mode_def, cam_pt) { }
    // ~CDead is implicit (VC7.1: ??_GCDead calls ~CCameraPointModeBase directly, as retail 0x0069E730; R-NFB12-3)
    virtual EMode GetModeType() const;                                   //  2 0x0069E0C0
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x0087BD20
};
FABLE_STATIC_ASSERT(sizeof(CCameraPointModeBase) == 0xc0);
FABLE_STATIC_ASSERT(sizeof(CSnapToPoint) == 0xd0);
FABLE_STATIC_ASSERT(sizeof(CFixedDolly) == 0xcc);
FABLE_STATIC_ASSERT(sizeof(CTrack) == 0xcc);
FABLE_STATIC_ASSERT(sizeof(CDead) == 0xc0);
}

float CTCCameraPointDefinitionBase::GetFOV()const{return FOV/360.0f;}
// Unary+ preserves each original float return while folding its scalar result into the constructor argument (landed 0x0069E2E0 text).
float CTCCameraPointGeneralCase::GetStringLength()const{return +(CameraStringLength);}
float CTCCameraPointGeneralCase::GetCageRadius()const{return +(CameraCageRadius);}
float CTCCameraPointGeneralCase::GetHeightOffset()const{return +(CameraHeightOffset);}
bool CTCCameraPointGeneralCase::IsAutoGoBehind()const{return AutoGoBehind;}
float CTCCameraPointGeneralCase::GetAutoGoBehindTime()const{return +(AutoGoBehindTime);}

bool CGameCameraManager::IsCameraAutoControl() const
{
    return UsingCameraManually ? false : true;
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoScriptedControl() const
{
    return PPendingScriptModule.Get() != 0;
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoScriptedControl()
{
    CCountedPointer<NCameraModes::CBase> scripted_control;
    scripted_control.Reset(new NCameraModes::CScriptedControl(*this, DEFAULT_CAMERA_MODE_DEF, PPendingScriptModule));
    SetCameraMode(scripted_control);
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoFixedPointMode() const
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointDefinitionBase* tc_cam_pt;
    cam_pt->PeekTC(&tc_cam_pt);
    return tc_cam_pt->IsFixedPoint();
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoFixedPointMode()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    SetCameraMode(new NCameraModes::CSnapToPoint(*this, DEFAULT_CAMERA_MODE_DEF, *cam_pt));
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoFixedDollyMode() const
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointDefinitionBase* ptc_cam_pt;
    cam_pt->PeekTC(&ptc_cam_pt);
    bool fixed_dolly = ptc_cam_pt->IsFixedDolly();
    return fixed_dolly;
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoFixedDollyMode()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    SetCameraMode(new NCameraModes::CFixedDolly(*this, DEFAULT_CAMERA_MODE_DEF, *cam_pt));
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoTrackMode() const
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointDefinitionBase* ptc_cam_pt;
    cam_pt->PeekTC(&ptc_cam_pt);
    bool track = ptc_cam_pt->IsTrack();
    return track;
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoTrackMode()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    SetCameraMode(new NCameraModes::CTrack(*this, DEFAULT_CAMERA_MODE_DEF, *cam_pt));
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoDead() const
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointDefinitionBase* ptc_cam_pt;
    cam_pt->PeekTC(&ptc_cam_pt);
    bool dead = ptc_cam_pt->IsDead();
    return dead;
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoDead()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    SetCameraMode(new NCameraModes::CDead(*this, DEFAULT_CAMERA_MODE_DEF, *cam_pt));
}

FABLE_FORCEINLINE bool CGameCameraManager::IsSwitchingIntoGeneralCase() const
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointDefinitionBase* ptc_cam_pt;
    cam_pt->PeekTC(&ptc_cam_pt);
    bool gen_case = ptc_cam_pt->IsGeneralCase();
    return gen_case;
}

FABLE_FORCEINLINE void CGameCameraManager::SwitchIntoGeneralCase()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    const CTCCameraPointGeneralCase* ptc_gen_case;
    cam_pt->PeekTC(&ptc_gen_case);
    CCountedPointer<NCameraModes::CBase> general_case;
    general_case.Reset(new NCameraModes::CStringAndCage(*this, DEFAULT_CAMERA_MODE_DEF,
        ptc_gen_case->GetStringLength(), ptc_gen_case->GetCageRadius(), ptc_gen_case->GetHeightOffset(),
        ptc_gen_case->IsAutoGoBehind(), ptc_gen_case->GetAutoGoBehindTime(), ptc_gen_case->GetFOV()));
    SetCameraMode(general_case);
}

void CGameCameraManager::UpdateTransitions()
{
    if (IsSwitchingIntoScriptedControl()) {
        SwitchIntoScriptedControl();
    } else if (PCurrentScriptModule.get() == 0) {
        if (!BlockModeChange && PendingMode.get() != 0) {
            SetCameraMode(PendingMode);
        } else if (IsCameraAutoControl() && NewAutoMode) {
            NewAutoMode = false;
            if (!AvailableCamPoints.empty()) {
                if (IsSwitchingIntoFixedPointMode()) {
                    SwitchIntoFixedPointMode();
                } else if (IsSwitchingIntoFixedDollyMode()) {
                    SwitchIntoFixedDollyMode();
                } else if (IsSwitchingIntoTrackMode()) {
                    SwitchIntoTrackMode();
                } else if (IsSwitchingIntoDead()) {
                    SwitchIntoDead();
                } else if (IsSwitchingIntoGeneralCase()) {
                    SwitchIntoGeneralCase();
                }
            } else {
                PushCurrentManualMode();
                UsingCameraManually = false;
                SetCameraMode(PendingMode);
            }
        }
    }
}