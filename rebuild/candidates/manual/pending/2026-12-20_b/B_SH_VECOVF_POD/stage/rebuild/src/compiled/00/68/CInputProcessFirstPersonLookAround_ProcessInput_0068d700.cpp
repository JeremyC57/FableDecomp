// CInputProcessFirstPersonLookAround::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- feed the analogue vector of game action 0x4b to the camera manager's first-person look vector: doubled for event kind 0xd, run through the stick dead-zone curve for kind 0x11
// Leaf: ?ProcessInput@CInputProcessFirstPersonLookAround@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// NF33 (2026-11-16): IsEventGameAction / GetControlMovementFromGameActionEvent respelled to the Ego_r.pdb + FableWin.pdb
//   CInputProcessGameBase spellings (EGameAction, const; the movement vector by reference).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068D700, length 129 bytes.
// Callees: CInputProcessGameBase::GetEventGameActionVector(long, const CInputEvent&, C2DVector*) @ 0x00687D00,
// CInputEvent::GetEventType @ 0x00A03B40, PreProcessStickVector(C2DVector*) @ 0x0068D5F0 (__fastcall), the current game
// camera's (CWorld +0x34) virtual slot 9 GetCameraManager(CGameCameraManager**), CGameCameraManager's look-vector
// setter @ 0x00697B60 (sibling of SetRightStickLookAroundVector @ 0x00697B10; manifest label propagated).
// Model: as the sibling CInputProcessCameraLookAround::ProcessInput 0x0068D790 (agent 143): the vector is an
// uninitialised frame local, the camera source is read into a local BEFORE the null-initialised out-pointer (which VC
// homes in the dead `event` argument slot). `v.x += v.x` gives `fadd st(0),st(0)`.
// B_SH_VECOVF_POD (2026-12-22): callee 0x00697B60 is CGameCameraManager::SetLeftStickLookAroundVector (Ego_r.pdb / FableWin.pdb). Bytes unchanged.
class CInputEvent;
class CProcessedInput;
class C2DVector { public:
    float x, y;
};
namespace { void __fastcall PreProcessStickVector(C2DVector& stick); }   // 0x0068D5F0 (file-static)
// Naming (NF160, 2026-11-20, q4300): the local CInputEvent model replaced by the shared engine/CInputEvent.h (Ego_r.pdb / FableWin.pdb
//   spellings): 0x00A03B40 GetEventType -> GetType.
#include "engine/CInputEvent.h"
class CGameCameraManager { public:
    void SetLeftStickLookAroundVector(const C2DVector& look);   // 0x00697B60
};
class CAIGameCameraBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetCameraManager(CGameCameraManager** camera);   // slot 9 (+0x24)
};
class CWorld { public:
    unsigned char      _pad[0x34];
    CAIGameCameraBase* PCurrentGameCamera;         // +0x34
    CAIGameCameraBase* GetCurrentGameCamera() { return PCurrentGameCamera; }
};
class CPlayer; class CGameDefinitionManager; class CMainGameComponent; class CGamePlayerInterface;
#include "engine/EGameAction.h"
class CInputProcessGameBase {                      // engine/CInputProcessGameBase.h layout
public:
    virtual void v00();
    unsigned char           _pad04[0x10];          // +0x04 CAInputProcess
    CWorld*                 World;                 // +0x14
    CPlayer*                MyPlayer;              // +0x18
    CGameDefinitionManager* DefinitionManager;     // +0x1c
    CMainGameComponent*     Component;             // +0x20
    CGamePlayerInterface*   PGamePlayerInterface;  // +0x24
    bool GetControlMovementFromGameActionEvent(EGameAction action, const CInputEvent& event, C2DVector& vector) const; // 0x00687D00
};
class CInputProcessFirstPersonLookAround : public CInputProcessGameBase {
public:
    virtual void ProcessInput(const CInputEvent& event, CProcessedInput& processed);
};

void CInputProcessFirstPersonLookAround::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    C2DVector look;
    if (!GetControlMovementFromGameActionEvent((EGameAction)(0x4b), event, look))
        return;
    if (event.GetType() == 0xd) {
        look.x += look.x;
        look.y += look.y;
    } else if (event.GetType() == 0x11) {
        PreProcessStickVector(look);
    }
    CAIGameCameraBase* source = World->GetCurrentGameCamera();
    CGameCameraManager* camera = 0;
    source->GetCameraManager(&camera);
    camera->SetLeftStickLookAroundVector(look);
}
// Naming (CX1 link-first, 2026-12-19): callee 0x0068D5F0 is the file-static `PreProcessStickVector(C2DVector&)` of this translation unit (Ego_r.pdb + FableWin.pdb ?PreProcessStickVector@?A0xc5e6a41b@@YIXAAVC2DVector@@@Z); the call now binds it in an anonymous namespace with the PDB signature (was a global-namespace declaration taking a pointer; same bytes).
