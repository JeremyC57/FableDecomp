// CGameCameraManager::SwitchIntoFixedPointMode() -- switch the camera to a new NCameraModes::CSnapToPoint mode on the first available camera point.
// Leaf: ?SwitchIntoFixedPointMode@CGameCameraManager@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E5D0, 145 bytes, thiscall, `ret`.
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): FableWin.pdb 0x022018C0 ?SwitchIntoFixedPointMode@CGameCameraManager@@AAEXXZ (one PDB name
//   set: Ego_r.pdb expands it); was the made-up ?SetSnapToFirstCamPointMode@CGameCameraManager@@QAEXXZ (in no PDB name set). Retail keeps this
//   out-of-line copy of the helper that UpdateTransitions 0x0069A2A0 expands; the landed 0x0069A2A0 text is the body here.
// Port (NFB12 run cam): the row-local CGameCameraManager / CCountedPointer / NCameraModes models replaced by the shared engine headers with the
//   opt-ins of the landed 0x0069A2A0 (FULL + UPDATETRANSITIONS); NCameraModes::CCameraPointModeBase / CSnapToPoint have no shared header and are the
//   0x0069A2A0 row-local models (FableWin.pdb members; retail sizes). Callees now bind their PDB spellings: CSnapToPoint ctor 0x0056E330
//   (Ego_r.pdb 0x005E3B40 / FableWin.pdb 0x02201B80), SetCameraMode 0x00697E20, DEFAULT_CAMERA_MODE_DEF 0x013BA8D8; the count block stores DeleteData 0x0056C0F0.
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
    virtual ~CDead();
    virtual EMode GetModeType() const;                                   //  2 0x0069E0C0
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x0087BD20
};
FABLE_STATIC_ASSERT(sizeof(CCameraPointModeBase) == 0xc0);
FABLE_STATIC_ASSERT(sizeof(CSnapToPoint) == 0xd0);
FABLE_STATIC_ASSERT(sizeof(CFixedDolly) == 0xcc);
FABLE_STATIC_ASSERT(sizeof(CTrack) == 0xcc);
FABLE_STATIC_ASSERT(sizeof(CDead) == 0xc0);
}

void CGameCameraManager::SwitchIntoFixedPointMode()
{
    const CThing* cam_pt = AvailableCamPoints.front().Get();
    SetCameraMode(new NCameraModes::CSnapToPoint(*this, DEFAULT_CAMERA_MODE_DEF, *cam_pt));
}
