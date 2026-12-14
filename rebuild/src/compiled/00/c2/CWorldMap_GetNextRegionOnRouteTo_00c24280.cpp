// Byte-exact reconstruction of CWorldMap::Take @ 0x00c24280
// __fastcall (this in ecx). Params (long,long) are unused -> epilogue is plain `ret`,
// so model with only the this pointer (ecx) to avoid ret N cleanup.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   helper at 0x00c242a0, this-call, returns an index in eax
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c24280 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Take@?$PKCFrallocStatic@VCSoundEventGroup@@@@UAEPAVCSoundEventGroup@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: CSoundEventGroup array, paired allocation and teardown in CSoundEventSet. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> T* PKCFrallocStatic<T>::Take()
{
    if (!AvailableCount)
        return 0;
    T* item = FreeList[GetReadIndex()];
    --AvailableCount;
    return item;
}
template CSoundEventGroup* PKCFrallocStatic<CSoundEventGroup>::Take();
