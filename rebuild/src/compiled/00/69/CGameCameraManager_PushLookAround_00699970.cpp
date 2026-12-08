// CGameCameraManager::PushLookAround() -- with a live observed thing and no script module holding the camera, switch to manual control and
// push the free look-around camera mode (NCameraModes::CRotateAround), playing ROTATE_START
// Leaf: ?PushLookAround@CGameCameraManager@@QAEXXZ
// Identity: Ego_r.pdb 0x006C0880 + FableWin.pdb 0x021F6AA0 ?PushLookAround@CGameCameraManager@@QAEXXZ; the right-stick input
//   CInputProcessControlCreatureRightStick::ProcessInput 0x0068D890 calls it. (0x00699A50 next to it is PushOrbitGame, run cam2.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00699970, 0xD3 bytes, thiscall, `ret`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, the
//   anonymous-namespace fastcall PlayCameraSoundThroughObservedThing 0x00698A30, operator new 0x00BFEA1A, NCameraModes::CBase::CBase(
//   CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) 0x0084E420, CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*)
//   0x0056C880, CGameCameraManager::SetCameraMode(CCountedPointer<NCameraModes::CBase>) 0x00697E20; the current script module's IsFinished (virtual slot 2).
//   String 0x0125C73C "ROTATE_START"; the anonymous-namespace DEFAULT_CAMERA_MODE_DEF 0x013BA8D8; CRotateAround vtable 0x0125C674.
// Port (NFB13 run cam2, acctB_b12b14 / F-NFB12-1, T3 nf314 / nf313 / nf345): the text of the landed TU-mate 0x00699A50 (row-local
//   manager / mode models, engine/CCountedPointer.h); was a donor-header model binding the stand-ins ?SetPendingMode@..UCCountedCameraMode@@,
//   ??0CCountedCameraMode@@, ??0CBase@NCameraModes@@QAE@PAVCGameCameraManager@@ABUCCameraModeDefPointer@@@Z, ?g_DefaultCameraModeDef@@ and the
//   data stand-in ?g_RotateAroundVTable@NCameraModes@@ for the vtable store.
// Shape: the script-module test is FableWin.pdb's ?IsUsingScriptedCameraMode@CGameCameraManager@@QBE_NXZ (Ego_r 0x006BE7A0), out of line in
//   retail at 0x00697AE0 in this TU (`pending != 0 || (current && !current->IsFinished())`) and auto-inlined here; written as one call it
//   leaves VC7.1 the inline budget to expand the CRotateAround ctor (the vtable store at 0x00699A22), which the open-coded test does not.
//   Modelled in-class inline so this row's object does not emit a second strong copy of the landed 0x00697AE0; its pick-any COMDAT copy
//   here is byte-equal to retail 0x00697AE0 (pk EQ): the early-return form with the PDB's CCountedPointer<CScriptModuleBase> members.
// Retail layout: PCurrentScriptModule +0xD4, PPendingScriptModule +0xDC (CCountedPointer<NCameraModes::CScriptModuleBase>, Ego_r.pdb), PObservedThing +0x100, UsingCameraManually +0x12C, BlockModeChange
//   +0x12D, PDef +0x134 (as 0x00699A50 / 0x00698B50).

class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

class CThing { public:
    unsigned char _pad[0x91];
    unsigned char m_flags91;                        // +0x91 bit 0 dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }
};
class CBaseObject;
struct CBaseIntelligentPointer {
    void* __vftable;
    void* Info;
    CBaseObject* GetPItem() const;                  // 0x00A01B50
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};

class CDefPointeeBase { public:
    virtual void v00();
    mutable long m_refCount;
    void AddRef() const { ++m_refCount; }
};
class CCameraModeDef : public CDefPointeeBase { public:};
class CCameraManagerDef : public CDefPointeeBase { public:};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }
};


namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30

namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8

class CGameCameraManager;
class CEnginePrimitivePrepareInfo;
namespace NCameraModes {
enum EMode { };
class CBase { public:
    // The retail 24-slot vtable (engine/NCameraModes_CBase.h order; Ego_r / FableWin spellings), declarations only, so this TU's
    //   pick-any vtable COMDAT has retail's length (vtgate2).
    CBase(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def);   // 0x0084E420
    virtual ~CBase();                                                        //  0 (??1 0x0056E0E0)
    virtual void Update() = 0;                                               //  1
    virtual EMode GetModeType() const = 0;                                   //  2
    virtual void OnCameraInsideObservedThing();                              //  3 0x0056E150
    virtual bool IsUseRightStickLookAround() const;                          //  4 0x0056E160
    virtual void PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) const;   //  5 0x0084D090
    virtual bool IsShortenOnOcclusion() const;                               //  6 0x0056E170
    virtual bool IsRaiseUpOnHeroNearby() const;                              //  7 0x0084D7C0
    virtual bool IsStretchAroundHero() const;                                //  8 0x0084D7D0
    virtual bool IsAvoidLandscape() const;                                   //  9 0x0056E180
    virtual bool IsFOVChange() const;                                        // 10 0x0056E190
    virtual bool IsTrackMeleeOpponents() const;                              // 11 0x0056E1A0
    virtual bool IsTrackMeleeOpponentsAutoFOVChange() const;                 // 12 0x0084CDE0
    virtual bool IsFinished() const;                                         // 13 0x0056E1B0
    virtual bool IsStringAndCage() const;                                    // 14 0x0056E1C0
    virtual float GetObservedThingCurrentMeshHeight() const;                 // 15 0x0084D8B0
    virtual void Recentre();                                                 // 16 0x0056E1D0
    virtual void UpdateSubComponents();                                      // 17 0x0084D2C0
    virtual float GetDefaultFOV() const;                                     // 18 0x0084D790
    virtual float GetDefaultRollAngle() const;                               // 19 0x0084D7A0
    virtual float GetDefaultObservedPositionZOffset() const;                 // 20 0x0084D7B0
protected:
    virtual void OnInit() = 0;                                               // 21
    virtual void OnDie() = 0;                                                // 22
    virtual void OnReset();                                                  // 23 0x0056E1E0
public:
    unsigned char _body[0xa0];
};
class CRotateAround : public CBase { public:        // vtable 0x0125C674 (RTTI CRotateAround), 0xC8 bytes
    CRotateAround(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) : CBase(manager, def) {}
    virtual void Update();                                                   //  1 0x0087BD70
    virtual EMode GetModeType() const;                                       //  2 0x0069E0F0
    virtual bool IsShortenOnOcclusion() const;                               //  6 0x0069E100
    virtual bool IsAvoidLandscape() const;                                   //  9 0x0069E120
    virtual bool IsFOVChange() const;                                        // 10 0x0069E110
    virtual float GetDefaultFOV() const;                                     // 18 0x0087BD40
    virtual float GetDefaultRollAngle() const;                               // 19 0x0087BD50
    virtual float GetDefaultObservedPositionZOffset() const;                 // 20 0x0087BD60
protected:
    virtual void OnInit();                                                   // 21 0x0087BF40
    virtual void OnDie();                                                    // 22 0x0069E130
public:
    // No user-declared destructor: retail ??_GCRotateAround 0x0069E750 calls ??1CBase@NCameraModes@@UAE@XZ 0x0056E0E0 directly (VC7.1 implicit dtor),
    //   so this TU's pick-any ??_G copy is retail's (symeq, run cam2 evidence).
    float StringLengthXY, HeightOffset, XAxis[3], YAxis[3], Theta;  // FableWin.pdb members after the CBase part
};
}

#include "engine/CCountedPointer.h"

namespace NCameraModes { class CScriptModuleBase { public: virtual ~CScriptModuleBase(); virtual void Update() = 0; virtual bool IsFinished() const; }; }   // as 0x00698B50

class CGameCameraManager {
public:
    virtual void v00();
    unsigned char _pad004[0xd0];
    CCountedPointer<NCameraModes::CScriptModuleBase> PCurrentScriptModule;   // +0xD4
    CCountedPointer<NCameraModes::CScriptModuleBase> PPendingScriptModule;   // +0xDC
    unsigned char _pad0e4[0x1c];
    CIntelligentPointer<CThing> PObservedThing;                     // +0x100
    unsigned char _pad108[0x24];
    bool UsingCameraManually;                                       // +0x12C
    bool BlockModeChange;                                           // +0x12D
    unsigned char _pad12e[0x6];
    const CCameraManagerDef* PDef_Object;                           // +0x134
    void SetCameraMode(CCountedPointer<NCameraModes::CBase> mode);  // 0x00697E20
    bool IsUsingScriptedCameraMode() const { if (PPendingScriptModule.IsNull()) { if (PCurrentScriptModule.IsNull() || PCurrentScriptModule->IsFinished()) return false; } return true; }
    void PushLookAround();
};

void CGameCameraManager::PushLookAround()
{
    if (PObservedThing.GetPItem() && !PObservedThing.GetPItem()->IsDead()) {
        if (!IsUsingScriptedCameraMode()) {
            BlockModeChange = true;
            UsingCameraManually = true;
            {
                CCharString sound("ROTATE_START", -1);
                const CCameraManagerDef* def = PDef_Object;
                PlayCameraSoundThroughObservedThing(PObservedThing.GetPItem(), *def, sound);
            }
            SetCameraMode(CCountedPointer<NCameraModes::CBase>(new NCameraModes::CRotateAround(*this, DEFAULT_CAMERA_MODE_DEF)));
        }
    }
}
