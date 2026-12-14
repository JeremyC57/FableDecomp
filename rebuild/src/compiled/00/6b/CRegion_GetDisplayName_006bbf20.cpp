//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Literal (NF413, 2026-11-25): HEAD compared against an extern data symbol that reloc_bindings.tsv bound to 0x0122D70E, retail's one
//   pooled "" (00 at 0x0122D70E, NUL-preceded); it is now that literal.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00605ce0/respell/006bbf20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetDisplayName@CRegion@@QBEABVCCharString@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CRegion.h"

const CCharString& CRegion::GetDisplayName() const
{
    if (DisplayName != "")
        return DisplayName;
    return Name;
}
