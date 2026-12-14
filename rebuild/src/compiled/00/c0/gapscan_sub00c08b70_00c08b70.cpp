// Null-guarded virtual call: `if (p) p->Slot14(1);` __fastcall p=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c08b70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteMe@CSoundSystem@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

void CSoundSystem::DeleteMe()
{
    delete this;
}
