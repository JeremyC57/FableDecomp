#ifndef FABLE_ENGINE_CJOYSTICKPOSITIONTRACKER_H
#define FABLE_ENGINE_CJOYSTICKPOSITIONTRACKER_H
// Hand-written (chunk 873, row 0x00488D10 CPlayer::InitInterfaces): the stick-gesture history CInputProcessCombat::PositionTracker.
// Ego_r.pdb: one member, RecentPositions, a deque<C2DVector> (STLport 4.6 deque: 0x28 bytes in retail, so CInputProcessCombat's
// next member sits at +0x50). The constructor is out of line: retail 0x00A0E0A0 (`lea ecx,[edi+28h] ; call 0x00A0E0A0` in
// InitInterfaces), Ego_r.pdb ??0CJoystickPositionTracker@@QAE@XZ (0x00B78760) and FableWin.pdb; ??1 is FableWin-only (inline in Ego_r).
// The deque is not modelled (no STLport deque in stlport/fable_containers.h yet): opaque bytes carry its size.
#ifdef FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_FRAMEUPDATE_ONE
class CInputEvent;
#endif
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER
#include "stlport/fable_deque.h"
#include "engine/C2DVector.h"
#endif
class CJoystickPositionTracker {
public:
    CJoystickPositionTracker();                                          // 0x00A0E0A0
#ifdef FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER
    // Retail opt-in (row 0x00488D10): the member as its type. ??_GCInputProcessCombat 0x0048D680 calls the deque's destructor 0x0048D520 at +0x28.
    std::deque<C2DVector> RecentPositions;                               // +0x00
#else
    unsigned char RecentPositions[0x28];                                 // +0x00 deque<C2DVector> (STLport 4.6)
#endif
#ifdef FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_FRAMEUPDATE_ONE
public:
    void FrameUpdate(CInputEvent const&);
#endif
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CJoystickPositionTracker) == 0x28);
#endif // FABLE_ENGINE_CJOYSTICKPOSITIONTRACKER_H
