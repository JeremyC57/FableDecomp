// `dynamic initializer for 'NAnimationEvents::PGameEventManager'' (0x013BABB4) -- the zero stores of its constructor are not needed for static storage; registers the exit destructor 0x01229560 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E440, 12 bytes.
// Name: Ego_r.pdb animation_event_manager.obj and FableWin.pdb have `dynamic initializer for 'PGameEventManager''; second source: the landed 0x006F90B0 GetGameEventManager reads it (kit E4_STATICS_1).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#include "fable_string.h"
#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE
#include "engine/NAnimationEvents_CManager.h"

CCountedPointer<NAnimationEvents::CManager> NAnimationEvents::PGameEventManager;   // 0x013BABB4
