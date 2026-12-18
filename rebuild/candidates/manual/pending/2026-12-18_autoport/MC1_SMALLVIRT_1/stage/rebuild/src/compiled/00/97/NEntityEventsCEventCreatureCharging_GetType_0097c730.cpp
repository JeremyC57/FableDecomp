// NEntityEvents::CEventCreatureCharging::GetType() const -- returns (EEventType)0x25
// Leaf: ?GetType@CEventCreatureCharging@NEntityEvents@@UBE?AW4EEventType@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097C730, 6 bytes, thiscall: `mov eax,25h ; ret`.
// Identity: slot 1 of NEntityEvents::CEventCreatureCharging's vtable 0x012989D4 (RTTI .?AVCEventCreatureCharging@NEntityEvents@@, the
//   only reference, 0x012989D8); Ego_r.pdb + FableWin.pdb name sets ?GetType@CEventCreatureCharging@NEntityEvents@@UBE?AW4EEventType@2@XZ.
// Model: engine/NEntityEvents_CEventCreatureCharging.h (CEventBase slot 1 GetType); the enumerator is unnamed in every source, so the
//   value is written as the cast the landed GetType siblings use (CEventDied 0x00669350).
#include "engine/NEntityEvents_CEventCreatureCharging.h"
namespace NEntityEvents { enum EEventType { }; }

NEntityEvents::EEventType NEntityEvents::CEventCreatureCharging::GetType() const
{
    return (EEventType)0x25;
}
