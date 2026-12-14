//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008263e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPosition@CCachedFile@@UBEJXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CCachedFile.h"

long CCachedFile::GetPosition() const
{
    return Position;
}
