// Address-of-member accessor (`lea`) at this+0x4. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29fa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetIndexSlot@CSoundEventGroup@@UAEPAJXZ
// Flags: /O2 /Oy /W3
// Descriptive: Table 012B40A4 slot 0 follows the matching member dispatch in CSoundEventGroup.h.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

long* CSoundEventGroup::GetIndexSlot()
{
    return &Index;
}
