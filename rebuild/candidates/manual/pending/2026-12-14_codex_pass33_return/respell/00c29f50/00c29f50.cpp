// Leaf: ??0CSoundEventGroup@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: Element type follows the shared libpk header, stride and paired allocator callbacks. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

CSoundEventGroup::CSoundEventGroup() : Index(-1), First(0) {}
