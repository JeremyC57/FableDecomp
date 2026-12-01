// CPlayerGui::ToggleLiveGui() -- flip the live-GUI mode (refused while it is off and the hero-information screens are open) and report the change to the game as an event: show-GUI event 0x1A carrying 0x2B, or hide event 0x42, for the main player
// Leaf: ?ToggleLiveGui@CPlayerGui@@QAEXXZ
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Grade: RELOCATION_MATCH with cl 13.10.3077 (RTM); the DDK 13.10.4035 build emits a different /GS prologue for this body.
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438310, length 192 bytes, plain `ret`; /GS frame (cookie 0x0139C8A8,
// __security_check_cookie 0x00BFE9F9).
// Callees: CGameEvent::AddData(long, const void*) 0x009F1760 (through the inline CGameEvent::AddSLONG),
// CPlayerManager::GetMainPlayerNumber 0x00449700 (CMainGameComponent::Get() 0x013B86A0 -> PlayerManager +0x1C),
// CMainGameComponent::AddGameEvent(const CGameEvent&) 0x0041649C.
// Layout: CPlayerGui retail offsets (as the landed ClearGui 0x00438230: engine/CPlayerGui.h is the PDB layout, 0x10
// high here): LiveGuiMode +0x2BE, PHeroInfoScreensManager (scoped_ptr<NHeroInformationScreens::CManager>) +0x32C;
// the manager's open flag at +0x34. CGameEvent (Ego_r.pdb, 40 bytes): Type +0, Player +4, Data[32] +5, EndPos +0x25,
// Valid +0x26, Replacement +0x27, deriving from CMemoryBuffer (landed 0x004159E0).
// Shape: one zero byte in dl serves the compare, the toggle and the event's zero stores; each arm builds its own
// event (sibling scopes, one frame slot) so VC hoists the shared constructor stores above the branch and tail-merges
// the player-number store and AddGameEvent call.
// CGameEvent: the shared engine/CGameEvent.h (NF571, 2026-12-01; one-binder closure, NF524 port_onto_header / R522-7): the stand-in
//   CMemoryBuffer::Copy (?Copy@CMemoryBuffer@@QAEXKPBX@Z) and the row-local CGameEvent : CMemoryBuffer (same members, offsets and inline
//   ctor) replaced by the header's FABLE_RETAIL_CGAMEEVENT_INLINE branch: the inline ctor and the out-of-line
//   ?AddData@CGameEvent@@QAEXJPBX@Z (0x009F1760, the target's self), reached through FableWin.pdb's inline ?AddSLONG@CGameEvent@@QAEXJ@Z
//   (FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE; was the row's AddLong, the same `AddData(sizeof(value), &value)` expansion).
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE
#include "engine/CGameEvent.h"

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PlayerManager;                      // +0x1c
    void AddGameEvent(const CGameEvent& event);         // 0x0041649C
};

enum {
    GAME_EVENT_LIVE_GUI_ON  = 0x1a,
    GAME_EVENT_LIVE_GUI_OFF = 0x42
};

namespace NHeroInformationScreens {
class CManager { public:
    unsigned char _pad00[0x34];
    bool          Open;                                 // +0x34
};
}

class CPlayerGui { public:
    unsigned char _pad000[0x2be];
    bool          LiveGuiMode;                          // +0x2be
    unsigned char _pad2bf[0x32c - 0x2bf];
    NHeroInformationScreens::CManager* PHeroInfoScreensManager;   // +0x32c scoped_ptr<NHeroInformationScreens::CManager>
    void ToggleLiveGui();
};

void CPlayerGui::ToggleLiveGui()
{
    if (!LiveGuiMode && PHeroInfoScreensManager->Open)
        return;
    LiveGuiMode = !LiveGuiMode;
    if (LiveGuiMode) {
        CGameEvent event(GAME_EVENT_LIVE_GUI_ON);
        event.AddSLONG(0x2b);
        event.Player = (signed char)CMainGameComponent::Get()->PlayerManager->GetMainPlayerNumber();
        CMainGameComponent::Get()->AddGameEvent(event);
    } else {
        CGameEvent event(GAME_EVENT_LIVE_GUI_OFF);
        event.Player = (signed char)CMainGameComponent::Get()->PlayerManager->GetMainPlayerNumber();
        CMainGameComponent::Get()->AddGameEvent(event);
    }
}