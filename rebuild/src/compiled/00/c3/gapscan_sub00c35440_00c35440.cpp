// Clear the member at this+0x8. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c35440 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Release@CVirtualPlayer@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::Release() { LoopsRemaining = 0; }
