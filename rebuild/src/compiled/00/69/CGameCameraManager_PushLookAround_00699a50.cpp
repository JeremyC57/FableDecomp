// CGameCameraManager::PushOrbitGame() -- with a live observed thing, switch to manual control and push the orbit-game camera mode
// (NCameraModes::COrbitGame), playing ROTATE_START
// Leaf: ?PushOrbitGame@CGameCameraManager@@QAEXXZ
// Name (NFB13 run cam2, T3 nf345): Ego_r.pdb 0x006C0960 + FableWin.pdb 0x021F6E30 ?PushOrbitGame@CGameCameraManager@@QAEXXZ; was a second
//   ?PushLookAround@CGameCameraManager@@QAEXXZ (that is 0x00699970: Ego_r 0x006C0880 / FableWin 0x021F6AA0, the CRotateAround push the
//   right-stick input 0x0068D890 calls). Evidence: both PDBs place PushOrbitGame right after PushLookAround, as retail 0x00699A50 follows
//   0x00699970; this body builds the COrbitGame mode (vtable 0x0125C6DC, RTTI COrbitGame); its one caller is the coin-golf tavern game's
//   CTCTavernGameCoinGolf::EnterGame 0x007D34A0. The default mode def is the anonymous-namespace DEFAULT_CAMERA_MODE_DEF and the sound helper
//   the anonymous-namespace fastcall PlayCameraSoundThroughObservedThing (as the landed 0x00698B50 / 0x0069A2A0 TU-mates).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00699A50, length 176 bytes, `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CCharString::CCharString(const char*, long) @ 0x0099EBF0,
// the `__fastcall` PlayCameraSoundThroughObservedThing(CThing*, const CCameraManagerDef*, const CCharString&)
// @ 0x00698A30, ~CCharString @ 0x0099EAE0, operator new @ 0x00BFEA1A, NCameraModes::CBase::CBase(
// CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) @ 0x0084E420 (labelled CActionParam_Constructor),
// CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) @ 0x0056C880 (an ICF-shared body, labelled for
// CFileInstaller::CFileInfo), CGameCameraManager::SetCameraMode(CCountedPointer<NCameraModes::CBase>) @ 0x00697E20.
// String 0x0125C73C "ROTATE_START"; the default camera mode def 0x013BA8D8; NCameraModes::COrbitGame vtable
// 0x0125C6DC, 0xBC bytes.
// Retail layout: see 0x00698B50 (PObservedThing +0x100, UsingCameraManually +0x12C, BlockModeChange +0x12D, PDef
// +0x134; engine/CGameCameraManager.h has the PDB offsets).
// Shape: the manager def is a named local read after the sound string (so the call order is retail's: PDef into a
// callee-saved register, the string pushed, GetPItem last); the liveness test is an inline IsDead() over the +0x91 flag byte
// (`(flags & 1) != 0`; a 1-bit bit-field copies the item to ecx and recolours &PObservedThing/def) and shares the constant 1
// with the two flag stores; the sound string is a named local in its
// own block; the orbit mode is a new-expression whose inline ctor calls the CBase ctor and stores its vtable, wrapped
// in a CCountedPointer argument built in place by the out-of-line raw-pointer ctor.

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
    unsigned char _body[0xb8];
};
class COrbitGame : public CBase { public:          // vtable 0x0125C6DC (RTTI COrbitGame)
    COrbitGame(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) : CBase(manager, def) {}
    virtual void Update();                                                   //  1 0x0087C150
    virtual EMode GetModeType() const;                                       //  2 0x0069E160
    virtual bool IsShortenOnOcclusion() const;                               //  6 0x0069E170
    virtual bool IsRaiseUpOnHeroNearby() const;                              //  7 0x0069E190
    virtual bool IsFOVChange() const;                                        // 10 0x0069E180
protected:
    virtual void OnInit();                                                   // 21 0x0087C070
    virtual void OnDie();                                                    // 22 0x0069E1A0
public:
    // No user-declared destructor: retail ??_GCOrbitGame 0x0069E770 calls ??1CBase@NCameraModes@@UAE@XZ 0x0056E0E0 directly (VC7.1 implicit dtor),
    //   so this TU's pick-any ??_G copy is retail's (symeq, run cam2 evidence).
};
}

#include "engine/CCountedPointer.h"

class CGameCameraManager {
public:
    virtual void v00();
    unsigned char _pad004[0xfc];
    CIntelligentPointer<CThing> PObservedThing;                     // +0x100
    unsigned char _pad108[0x24];
    bool UsingCameraManually;                                       // +0x12C
    bool BlockModeChange;                                           // +0x12D
    unsigned char _pad12e[0x6];
    const CCameraManagerDef* PDef_Object;                           // +0x134
    void SetCameraMode(CCountedPointer<NCameraModes::CBase> mode);  // 0x00697E20
    void PushOrbitGame();
};

void CGameCameraManager::PushOrbitGame()
{
    if (PObservedThing.GetPItem() && !PObservedThing.GetPItem()->IsDead()) {
        BlockModeChange = true;
        UsingCameraManually = true;
        {
            CCharString sound("ROTATE_START", -1);
            const CCameraManagerDef* def = PDef_Object;
            PlayCameraSoundThroughObservedThing(PObservedThing.GetPItem(), *def, sound);
        }
        SetCameraMode(CCountedPointer<NCameraModes::CBase>(new NCameraModes::COrbitGame(*this, DEFAULT_CAMERA_MODE_DEF)));
    }
}