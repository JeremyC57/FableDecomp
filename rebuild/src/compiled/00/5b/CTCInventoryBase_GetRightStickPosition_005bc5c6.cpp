// NInventory::CTCInventoryBase::GetRightStickPosition(C2DVector&) -- stores the right analogue stick vector of the main player's pad when a stick event is queued, else (0, 0)
// Leaf: ?GetRightStickPosition@CTCInventoryBase@NInventory@@QAEXAAVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC5C6, 114 bytes; frame-pointer size TU
// (`#pragma optimize("s", on)`), `ret 4`: a void member with an out reference (no
// `mov eax` before the return).
// Callees: CInputEvent::CInputEvent() @ 0x00A04410 / ~CInputEvent() @ 0x00A03B30 (0x34-byte frame object),
//          CTCBase::GetPlayerManager() @ 0x00686D40, CPlayerManager::GetMainPlayer() @ 0x00449970,
//          CPlayer::GetJoystickDeviceNumber() @ 0x00487510, CInputManager::IsJoystickEventInQueue(long type, long device,
//          CInputEvent*, long player) @ 0x009F4C60 on the input manager global @ 0x013B8388 (event type 0x12),
//          CInputEvent::GetJoystickPosition() const @ 0x00A043A0 (C2DVector by hidden pointer).
// Shape: the player number is computed before the manager load and the pushes (a call result in the argument
// list); `out = event.GetJoystickPosition()` comes back into a frame temporary ([ebp-8]) copied as two dwords; the
// fallback stores the two zero members directly (`fldz ; fstp` twice, the size-TU zero form; a
// `C2DVector(0, 0)` temporary adds a frame copy); one shared dtor call.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
// wfr3 C17 (2026-12-02, u11): the local CInputEvent model replaced by the shared engine/CInputEvent.h (Ego_r.pdb CInputEvent, 0x34
//   bytes; ctor 0x00A04410 / dtor 0x00A03B30 out of line) with FABLE_RETAIL_CINPUTEVENT_ACCESSORS: the 0x00A043A0 call binds the
//   Ego_r.pdb / FableWin.pdb ?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ (was the invented GetAnalogueVector), as the landed
//   NF160 rows 0x00690480 / 0x00689C40 / 0x0068CAC0 do. Name-only: the bytes are unchanged.
//   C2DVector is engine/C2DVector.h (X / Y), not a row-local class (coordinator fix at the C17 landing; object identical).
#include "engine/C2DVector.h"
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#include "engine/CInputEvent.h"
#pragma optimize("s", on)


class CInputManager { public:
    bool IsJoystickEventInQueue(EInputEventType type, long button, CInputEvent& event, long device) const;  // 0x009F4C60
};

extern CInputManager* GPInputManager;                   // 0x013B8388 ?GPInputManager@@3PAVCInputManager@@A

class CPlayer { public:
    long GetJoystickDeviceNumber() const;                    // 0x00487510 ?GetJoystickDeviceNumber@CPlayer@@QBEJXZ
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCBase { protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40 (Ego_r.pdb CTCBase, protected)
};

namespace NInventory {

class CTCInventoryBase : public ::CTCBase { public:
    void* __vftable;                                 // +0x00
    void* ParentThing;                               // +0x04 CTCBase

    void GetRightStickPosition(C2DVector& out);      // Ego_r.pdb / FableWin.pdb: non-const
};

void CTCInventoryBase::GetRightStickPosition(C2DVector& out)
{
    CInputEvent event;
    if (GPInputManager->IsJoystickEventInQueue((EInputEventType)0x12, 0, event, GetPlayerManager().GetMainPlayer().GetJoystickDeviceNumber()))
        out = event.GetJoystickPosition();
    else {
        out.X = 0.0f;
        out.Y = 0.0f;
    }
}

}