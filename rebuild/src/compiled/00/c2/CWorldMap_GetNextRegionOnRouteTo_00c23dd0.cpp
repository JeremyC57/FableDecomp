//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Byte-exact reconstruction of CWorldMap::Take @ 0x00c23dd0
//   member fn @ 0xc23df0 (__fastcall, returns long index)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c23dd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Take@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@UAEPAUPKCTRRedblackNode@@XZ
// Descriptive: libpk node allocator, from the ring in the tree constructor and the PKCFrallocStatic.h diagnostics.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> T* PKCFrallocStatic<T>::Take()
{
    if (!AvailableCount)
        return 0;
    T* node = FreeList[GetReadIndex()];
    --AvailableCount;
    return node;
}
template PKCTRRedblackNode* PKCFrallocStatic<PKCTRRedblackNode>::Take();
