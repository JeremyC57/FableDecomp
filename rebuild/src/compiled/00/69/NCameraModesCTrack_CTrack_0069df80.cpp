// NCameraModes::CTrack::CTrack(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt) -- the camera-mode
//   root (0x0084E420), the inline CCameraPointModeBase (its vtable, PCameraPoint built from &cam_pt), this class's vtable, ZTargeting = false
// Leaf: ??0CTrack@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVCThing@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x000069DF80, 78 bytes (80 with padding), thiscall, `ret 0Ch`.
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): FableWin.pdb 0x02200B10 (one PDB name set) ??0CTrack@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVCThing@@@Z;
//   was ??0CTrack@NCameraModes@@QAE@PAVCGameCameraManager@@PBVCCameraModeDef@@PBVCThing@@@Z (pointer parameters of a row-local model). Retail 0x0069A2A0 (UpdateTransitions) calls 0x000069DF80 where the landed
//   0x0069A2A0 row calls this spelling.
// Port (NFB12 run cam): the row-local CBaseIntelligentPointer / CIntelligentPointer / NCameraModes::CBase models replaced by the shared
//   engine/CIntelligentPointer.h and engine/NCameraModes_CBase.h (CYLINDER: the CBase constructor 0x0084E420 now binds its PDB spelling
//   ??0CBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z), with the opt-ins of the landed 0x0069A2A0;
//   NCameraModes::CCameraPointModeBase / CTrack have no shared header and are the 0x0069A2A0 row-local models (FableWin.pdb members,
//   retail sizes), with the three virtuals retail's CTrack vtable 0x0125C50C adds (rtti-vtables-full.tsv; the vtable and its ??_G are pick-any
//   COMDATs this TU emits): OnInitLeaf (slot 24 0x0087B840), OnDieLeaf (25, 0x0087B830) and the new slot 30 GoBehindPlayer(float) 0x0087B820
//   (Ego_r.pdb + FableWin.pdb ?OnInitLeaf / ?OnDieLeaf@CTrack@NCameraModes@@UAEXXZ, ?GoBehindPlayer@CTrack@NCameraModes@@UAEXM@Z). No destructor
//   is declared: retail's ??_G 0x0069E6E0 calls the base destructor with no CTrack vtable store (VC7.1's implicit one). Vtables stored: 0x0124DDDC CCameraPointModeBase, 0x01237F1C CIntelligentPointer, 0x0125C50C CTrack.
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
    virtual EMode GetModeType() const;                                   //  2 0x0069DFD0
    virtual void OnInitLeaf();                                           // 24 0x0087B840
    virtual void OnDieLeaf();                                            // 25 0x0087B830
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x0087B910
    virtual void GoBehindPlayer(float time);                             // 30 0x0087B820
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

NCameraModes::CTrack::CTrack(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
    : CCameraPointModeBase(cam_man, cam_mode_def, cam_pt), ZTargeting(false)
{
}
