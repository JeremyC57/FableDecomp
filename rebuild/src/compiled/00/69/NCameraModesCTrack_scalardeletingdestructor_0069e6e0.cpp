// NCameraModes::CTrack::`scalar deleting destructor'(unsigned int) -- the implicit destructor (the base CCameraPointModeBase destructor, out
//   of line), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCTrack@NCameraModes@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E6E0, 30 bytes (+ int3 padding), thiscall, `ret 4`: `push esi ; mov esi,ecx ;
//   call ??1CCameraPointModeBase 0x0056E2D0 ; test byte ptr [esp+8],1 ; je skip ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ;
//   skip: mov eax,esi ; pop esi ; ret 4` (byte-identical in shape to ??_GCDead 0x0069E730).
// Name (NFB13 run cam2, 2026-12-08; acctB_b12b14 / F-NFB12-1): FableWin.pdb ??_GCTrack@NCameraModes@@UAEPAXI@Z (0x02200B90; Ego_r.pdb has
//   the ??_E twin ??_ECTrack@NCameraModes@@UAEPAXI@Z as a PUB32). Slot 0 of the retail CTrack vtable 0x0125C50C, whose COL 0x0133EADC names
//   the type descriptor .?AVCTrack@NCameraModes@@; slot 27 is the landed ?UpdateDesiredPos@CTrack@NCameraModes@@UAEXAAVC3DVector@@@Z
//   0x0087B910. Was the free __fastcall stand-in ?CTrack_scalar_deleting_destructor@@YIPAXPAUCTrack@@HI@Z, which called a made-up CTrack_dtor.
// Port: the class models of the landed 0x0069E730 (??_GCDead), with the CTrack of the landed ctor 0x0069DF80 (members +0xC0..+0xC8, size 0xCC)
//   in place of CDead; the constructor is inline here only so this TU emits the vtable. As there, CTrack declares no destructor:
//   retail's ??_G calls the base destructor directly with no CTrack vtable store, which is VC7.1's implicit destructor (FableWin.pdb's
//   ??1CTrack 0x02200BD0 is that debug build's implicit copy). CTrack's own virtuals, from the retail vtable and the PDB names:
//   GetModeType slot 2 0x0069DFD0, OnInitLeaf 24 0x0087B840, OnDieLeaf 25 0x0087B830, UpdateDesiredPos 27 0x0087B910 and the new virtual
//   GoBehindPlayer(float) slot 30 0x0087B820 (Ego_r ?GoBehindPlayer@CTrack@NCameraModes@@UAEXM@Z).
// Shape: nothing constructs a CTrack in this TU but the scaffolding below; the vtable (and with it this ??_G, both pick-any COMDATs) is
//   emitted because the scaffolding runs the inline constructor, which stores the vtable.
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
class CTrack : public CCameraPointModeBase {
public:
    CTrack(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CCameraPointModeBase(cam_man, cam_mode_def, cam_pt), ZTargeting(false) { }   // out of line in retail at 0x0069DF80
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
FABLE_STATIC_ASSERT(sizeof(CCameraPointModeBase) == 0xc0);
FABLE_STATIC_ASSERT(sizeof(CTrack) == 0xcc);   // operator new(0xCC) at 0x0069A5C6
}

namespace {
// Fidelity: scaffolding, not retail: the smallest use of CTrack's inline constructor, so this TU emits CTrack's vtable and with it the scalar
// deleting destructor (both pick-any COMDATs). Internal to this TU.
NCameraModes::CBase* ReferenceTrackVtable(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
{
    return new NCameraModes::CTrack(cam_man, cam_mode_def, cam_pt);
}
}
