// Byte-exact reconstruction of CWorldMap::GetNextRegionOnRouteTo @ 0x00c24020
// __fastcall(self); harness rewrites __fastcall->__fastcall.
// Layout: +0x08 = count (long), +0x14 = long* array base.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   callee member at 0xc24040, takes self in ecx; return value ignored but
//   leaves the count value live in eax so the caller reuses it as index.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c24020 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Take@?$PKCFrallocStatic@UCCodaPlayback@@@@UAEPAUCCodaPlayback@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: CCodaPlayback array, paired allocation and teardown in CSoundEventSet. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> T* PKCFrallocStatic<T>::Take()
{
    if (!AvailableCount)
        return 0;
    T* item = FreeList[GetReadIndex()];
    --AvailableCount;
    return item;
}
template CCodaPlayback* PKCFrallocStatic<CCodaPlayback>::Take();
