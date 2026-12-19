// CTCBoastUI::Deactivate() -- a pending activation is cancelled; when the UI is already active it hands the camera back to automatic control, marks Quitting and closes the player GUI
// Leaf: ?Deactivate@CTCBoastUI@@QAEXXZ
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x005E1350 + FableWin.pdb 0x0239EBD0 ?Deactivate@CTCBoastUI@@QAEXXZ, the spelling the retail callers
//   (five call sites: 0x00426C07, AllowUIToOpen 0x0056A945, 0x005E4784, 0x00782899, 0x008A0CA4) bind at 0x0056A880; was the local
//   `Deactivate` of a made-up CTCBoastUI_Retail model. Now on the shared engine/CTCBoastUI.h retail branch.
// Selection: `inline` + the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", r16 /
//   0x008C3510 form): BoastTaken 0x0056A980 inlines Deactivate and still emits a pick-any copy, comdat_cmp IDENTICAL to this row's.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pEngine (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056A880, length 55 bytes (+ int3 padding).
// Callees: CGameCameraManager::SetAutomaticCameraControl @ 0x00699090 (no arguments), CPlayerGui::Close
// @ 0x004374B0 (tail jump; manifest "CPlayerGui::Open" is propagated, the landed 0x005BD597 names it Close).
// Globals: the engine singleton @ 0x013B86A0 (+0x24 -> +0x34 = the camera manager) and the player GUI
// @ 0x013B8790.
// Layout: engine/CTCBoastUI.h retail branch (FABLE_RETAIL_CTCBOASTUI: the retail 12-byte map and vector, Active +0x18,
// Quitting +0x28, AllowedToOpen +0x29, ActivationRequested +0x2a, ActivateLater +0x2b).
// Shape: nested ifs; the inner else clears ActivationRequested; the Close call is the last statement
// so it becomes the sibling-call jmp with the global loaded into ecx.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTUI
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "engine/CTCBoastUI.h"
class CGameCameraManager { public:
    void SetAutomaticCameraControl();                       // 0x00699090
};

struct CGameWorldCalls {                                    // reached through the engine singleton at +0x24
    unsigned char       _pad00[0x34];
    CGameCameraManager* m_pCameraManager;                   // +0x34
};

class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:                                       // the engine singleton behind 0x013B86A0
    unsigned char    _pad00[0x24];
    CGameWorldCalls* m_pWorld;                              // +0x24
};

#include "engine/CTBaseSingletonNoDefaultAlloc.h"   // CPlayerGui singleton: private static PClass 0x013B8790, inline Get()
class CPlayerGui { public:
public:
    void Open();   // 0x004374B0
};

inline void CTCBoastUI::Deactivate()
{
    if (ActivationRequested) {
        if (Active) {
            CMainGameComponent::Get()->m_pWorld->m_pCameraManager->SetAutomaticCameraControl();
            Quitting = true;
            CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Open();
        } else {
            ActivationRequested = false;
        }
    }
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CTCBoastUI::*DeactivatePtr)();
DeactivatePtr AddressOfDeactivate() { return &CTCBoastUI::Deactivate; }
}
