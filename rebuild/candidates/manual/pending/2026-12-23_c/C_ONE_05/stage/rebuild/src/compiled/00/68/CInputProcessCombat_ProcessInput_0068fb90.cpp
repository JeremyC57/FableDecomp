// CInputProcessCombat::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- once per frame, pull this player's pending joystick event of kind 0x11 out of the input manager's queue into the combat input's own event queue; then run the combat input processing for this event
// Leaf: ?ProcessInput@CInputProcessCombat@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068FB90, length 112 bytes.
// Callees: CWorld::GetFrame @ 0x0049D870 (static, twice), CInputEvent::CInputEvent() @ 0x00A04410 / ~CInputEvent @ 0x00A03B30
// (a scratch event, as the landed CInputProcessTargetLockCycleTargets::Update), CPlayer::GetPlayerNumber @ 0x00487510
// (manifest "CWorld::DrawGetEnvironment" propagated), CInputManager::IsJoystickEventInQueue(EInputEventType, long,
// CInputEvent*, long) @ 0x009F4C60 on the global input manager @ 0x013B8388, the queue push @ 0x00A0DFC0 on the member at
// +0x28, CInputProcessCombat::ProcessCombatInput @ 0x0068F470.
// Shape: the frame number is fetched again for the store (two calls); the scratch event lives in its own block.
class CInputEvent {
public:
    unsigned char _body[0x34];
    CInputEvent();                                 // 0x00A04410
    ~CInputEvent();                                // 0x00A03B30
};
class CProcessedInput;
class CWorld { public: static long __fastcall GetFrame(); };                  // 0x0049D870
enum EInputEventType { };
class CInputManager {
public:
    bool IsJoystickEventInQueue(EInputEventType type, long button, CInputEvent& event, long device) const;   // 0x009F4C60
};
extern CInputManager* GPInputManager;                   // 0x013B8388 ?GPInputManager@@3PAVCInputManager@@A
class CPlayer {
public:
    long GetJoystickDeviceNumber() const;                  // 0x00487510 Ego_r/FableWin ?GetJoystickDeviceNumber@CPlayer@@QBEJXZ (agentNF16: was GetPlayerNumber)
};
#define FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_FRAMEUPDATE_ONE
#include "engine/CJoystickPositionTracker.h"   // FrameUpdate 0x00A0DFC0
class CWorld; class CGameDefinitionManager; class CMainGameComponent; class CGamePlayerInterface;
class CInputProcessGameBase {                      // engine/CInputProcessGameBase.h layout
public:
    virtual void v00();
    unsigned char           _pad04[0x10];          // +0x04 CAInputProcess
    CWorld*                 World;                 // +0x14
    CPlayer*                MyPlayer;              // +0x18
    CGameDefinitionManager* DefinitionManager;     // +0x1c
    CMainGameComponent*     Component;             // +0x20
    CGamePlayerInterface*   PGamePlayerInterface;  // +0x24
};
class CInputProcessCombat : public CInputProcessGameBase {
public:
    CJoystickPositionTracker PositionTracker;      // +0x28
    long             m_lastJoystickFrame;          // +0x50
    virtual void ProcessInput(const CInputEvent& event, CProcessedInput& processed);
    private: void ProcessCombatInput(const CInputEvent& event, CProcessedInput& processed); public:   // 0x0068F470
};

void CInputProcessCombat::ProcessInput(const CInputEvent& event, CProcessedInput& processed)
{
    if (m_lastJoystickFrame != CWorld::GetFrame()) {
        m_lastJoystickFrame = CWorld::GetFrame();
        CInputEvent joystickEvent;
        if (GPInputManager->IsJoystickEventInQueue((EInputEventType)0x11, 0, joystickEvent, MyPlayer->GetJoystickDeviceNumber()))
            PositionTracker.FrameUpdate(joystickEvent);
    }
    ProcessCombatInput(event, processed);
}