// NCameraModes::CDead::`scalar deleting destructor'(unsigned int) -- the empty destructor (the base CCameraPointModeBase destructor, out of
//   line), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCDead@NCameraModes@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E730, 30 bytes (+ int3 padding), thiscall, `ret 4`: `push esi ; mov esi,ecx ;
//   call ??1CCameraPointModeBase 0x0056E2D0 ; test byte ptr [esp+8],1 ; je skip ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ;
//   skip: mov eax,esi ; pop esi ; ret 4`.
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): Ego_r.pdb + FableWin.pdb ??_GCDead@NCameraModes@@UAEPAXI@Z (Ego_r ??_E twin,
//   FableWin 0x021FF060); slot 0 of the retail CDead vtable 0x0125C5F4. Was the free __fastcall stand-in
//   ?CDead_scalar_deleting_destructor@@YIPAXPAUCDead@@HI@Z, which called a made-up CDead_dtor.
// Port (NFB12 run cam): the class models of the landed 0x0069A2A0 (NCameraModes::CBase from engine/NCameraModes_CBase.h CYLINDER, with its
//   opt-ins; CCameraPointModeBase / CDead have no shared header). One difference from that row's model, what retail's bytes show: CDead
//   declares no destructor: retail's ??_G calls the base destructor directly, with no CDead
//   vtable store and no ~CDead call, which is VC7.1's implicit destructor (a user-declared empty one, even inline, is emitted out of line as
//   `mov [ecx],??_7CDead ; jmp ??1CCameraPointModeBase` and called; FableWin.pdb's ??1CDead is that debug build's implicit copy).
//   The base's inline empty protected destructor (the 0x0069A2A0 / 0x0056E2F0 model) is called out of line here, as retail does
//   (??1CCameraPointModeBase@NCameraModes@@MAE@XZ, 0x0056E2D0; this TU's COMDAT copy and ??_GCCameraPointModeBase are pick-any EQ).
// Shape: nothing constructs a CDead in this TU but the scaffolding below; the vtable (and with it this ??_G, both pick-any COMDATs) is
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
class CDead : public CCameraPointModeBase {
public:
    CDead(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
        : CCameraPointModeBase(cam_man, cam_mode_def, cam_pt) { }
    virtual EMode GetModeType() const;                                   //  2 0x0069E0C0
    virtual void UpdateDesiredPos(C3DVector& pos);                       // 27 0x0087BD20
};
FABLE_STATIC_ASSERT(sizeof(CCameraPointModeBase) == 0xc0);
FABLE_STATIC_ASSERT(sizeof(CDead) == 0xc0);
}

namespace {
// Fidelity: scaffolding, not retail: the smallest use of CDead's inline constructor, so this TU emits CDead's vtable and with it the scalar
// deleting destructor (both pick-any COMDATs). Internal to this TU.
NCameraModes::CBase* ReferenceDeadVtable(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& cam_pt)
{
    return new NCameraModes::CDead(cam_man, cam_mode_def, cam_pt);
}
}
