// CPlayer::InitModeViewHero(EPlayerMode, CProcessedInput*) -- attach the view-hero input processes, reset the GUI's spirit health display and hide its bottom half, then push a CMoveOnCylinder camera mode built from the CAMERA_MODE_PC_VIEW_HERO definition
// Leaf: ?InitModeViewHero@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// (Ego_r.pdb / FableWin.pdb, private: the engine/CPlayer.h FABLE_RETAIL_PLAYER declaration, with EPlayerMode from engine/EPlayerMode.h
// through the header. NF551 moved the body off the CPlayer_Methods carrier onto the header class.)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00636E90, length 299 bytes, `ret 8` (a CPlayer::PlayerModeInfo InitFunc).
// Callees: CAInputProcess::AddToInterface(CGamePlayerInterface*) (virtual slot 1, x3), CPlayerGui forwarder 0x004378E0
// (PDrawSpiritsHealth +0x160 -> 0x00643EA2; propagated labels) on g_pPlayerGui 0x013B8790, CCharString(const char*,
// long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0 (static `__fastcall`),
// CDefinitionManager::GetDef<CCameraModeDef> 0x00637650, the world's +0x34 object's slot 9 GetCameraManager (+0x24),
// operator new 0x00BFEA1A (the 0xd0-byte mode and the 12-byte count block), NCameraModes::CBase(CGameCameraManager*,
// const CDefPointer<const CCameraModeDef>&) 0x0084E420 (CMoveOnCylinder vtable 0x0125A064 stored after it), the
// counted pointer's destroy function 0x0056C0F0, CGameCameraManager::PushCameraMode(CCountedPointer<CBase>)
// 0x006987A0, the def's virtual slot 1 (the long release). Literal "CAMERA_MODE_PC_VIEW_HERO" 0x0125A0C4.
// Layout: engine/CPlayer.h (PlayerInterface +0x0C, World +0x1C, the scoped_ptr<CInputProcess*> members); retail CPlayerGui DisplayBottomHalfGUI +0x330 (PDB +0x35c less the 12/4-byte containers).
// Shape: the landed SetSnapToFirstCamPointMode (0x0069E5D0) by-value CCountedPointer built in the argument area and
// the landed DecRef/GetRefCount pointee Release (0x00BBDCB0) for the CDefPointer destructor; the camera manager out
// pointer is not initialised; the mode's constructor is __forceinline inside the new-expression.
// Layout (supersedes any local-model note above): engine/CPlayerGui.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "fable_compiler.h"
// NF49 (round 7): the def and manager classes come from the shared headers (were local CCharString / CDefPointee / CDefPointer / CCameraModeDef / CGameDefinitionManager models):
// GetDef 0x00637650 is the member template ??$GetDef@VCCameraModeDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
// (FableWin.pdb; by-name lookup, out of line in retail, declared only as the row had it); FABLE_RETAIL_CGAMEDEFINITIONMANAGER drops
// the default-path GetDef that would hide it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCameraModeDef.h"
class CCameraModeDef;                                  // (the header's default branch declares nothing; no member is read here)
#define CPlayerGui CPlayerGuiDonor
#include "engine/CPlayerGui.h"
#undef CPlayerGui
#define FABLE_RETAIL_PLAYER
#include "engine/CPlayer.h"

class CProcessedInput;
void* operator new(unsigned int size);                 // 0x00BFEA1A


class CAInputProcess { public:
    virtual void VFunc00();
    virtual bool AddToInterface(CGamePlayerInterface* playerInterface);   // slot 1 (+0x04)
};

class CPlayerGui : public CPlayerGuiDonor {
 public:
    void ResetDrawSpiritsHealth();                     // 0x004378E0
};
extern CPlayerGui* g_pPlayerGui;                       // 0x013B8790


// Caller edit (LF6 follow-up to LF6_CPCALL_2): the local count-block / CCountedPointer model retires onto the shared
// engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount / DeleteFunc / Data).
// Its pick-any copy of CCountedPointer<NCameraModes::CBase>::CCountedPointer(CBase*) (home 0x0056C880) now stores
// DeleteData 0x0056C0F0 under its PDB spelling ?DeleteData@?$CCountedPointer@VCBase@NCameraModes@@@@SIXPAX@Z (was the made-up,
// unresolved ?Destroy_0056c0f0@@YIXPAX@Z); DeleteData is declared only (its home row 0x0056C0F0 defines it).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"

class CGameCameraManager;
namespace NCameraModes {
    class CBase { public:
        CBase(CGameCameraManager* manager, const CDefPointer<const CCameraModeDef>& def);   // 0x0084E420
        virtual ~CBase();
        unsigned char _body[0xd0 - 4];
    };
    struct CMoveOnCylinder : CBase {                   // vtable 0x0125A064
        FABLE_FORCEINLINE CMoveOnCylinder(CGameCameraManager* manager, const CDefPointer<const CCameraModeDef>& def) : CBase(manager, def) { }
        virtual ~CMoveOnCylinder();
    };
}
class CGameCameraManager {
public:
    void PushCameraMode(CCountedPointer<NCameraModes::CBase> mode);   // 0x006987A0
};
struct CCameraManagerSource {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetCameraManager(CGameCameraManager** camera);   // slot 9 (+0x24)
};
class CWorld { public:
    unsigned char         _pad00[0x34];
    CCameraManagerSource* CameraSource;                // +0x34
};

void CPlayer::InitModeViewHero(EPlayerMode mode, CProcessedInput* input)
{
    (void)mode; (void)input;
    reinterpret_cast<CAInputProcess*>(InputProcessLeftStickLookAround_ptr)->AddToInterface(PlayerInterface);
    reinterpret_cast<CAInputProcess*>(InputProcessBButtonExitMode_ptr)->AddToInterface(PlayerInterface);
    reinterpret_cast<CAInputProcess*>(InputProcessToggleViewHeroMode_ptr)->AddToInterface(PlayerInterface);
    g_pPlayerGui->ResetDrawSpiritsHealth();
    g_pPlayerGui->DisplayBottomHalfGUI = false;
    CDefPointer<const CCameraModeDef> def;
    CGameDefinitionManager::Get().GetDef("CAMERA_MODE_PC_VIEW_HERO", &def);
    CGameCameraManager* camera;
    ((CWorld*)World)->CameraSource->GetCameraManager(&camera);
    camera->PushCameraMode(CCountedPointer<NCameraModes::CBase>(new NCameraModes::CMoveOnCylinder(camera, def)));
}