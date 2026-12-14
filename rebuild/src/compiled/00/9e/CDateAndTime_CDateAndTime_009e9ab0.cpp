// Zero the first 7 dword members and return `this`. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009e9ab0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDateAndTime@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#include "engine/CDateAndTime.h"

CDateAndTime::CDateAndTime()
    : Year(0), Month(0), Day(0), Hour(0), Minute(0), Second(0), Millisecond(0)
{
}
