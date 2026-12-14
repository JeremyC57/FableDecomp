//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Stand-in (owner rule 2026-11-05): Close for CDataInputStream::Close; RTTI vtable slot ?Close@CDataInputStream@@UAEXXZ + PDB name set (egor/fablewin).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00589402/respell/00993c80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?Close@CDataInputStream@@UAEXXZ
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

void CDataInputStream::Close()
{
    StreamPos = 0;
    StreamSize = 0;
    SourceChunkStreamPos = 0;
    SourceChunkBytesRemaining = 0;
    CurrentSourcePtr = 0;
}
