// Member getter at this+0x68. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c0a550 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetEventTriggers@CSoundSystem@@UAEPAVCEventTriggers@LHA@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

LHA::CEventTriggers* CSoundSystem::GetEventTriggers()
{
    return reinterpret_cast<LHA::CEventTriggers*>(Triggers);
}
