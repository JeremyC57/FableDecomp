// Forward to vtable slot 8 of the sub-object pointer at this+0x4, passing
// `this` and the stack argument. __fastcall this=ecx (ret 4).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c231e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?FindByKey@CVtable_012b38a8@@UAEPAVCUnprovenListItem_012b3a38@@PBX@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 17 of the sound event set at 012b38a8.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

CUnprovenListItem_012b3a38* CVtable_012b38a8::FindByKey(const void* key)
{
    return static_cast<CUnprovenListItem_012b3a38*>(m_pImpl->FindByKey(this, key));
}
