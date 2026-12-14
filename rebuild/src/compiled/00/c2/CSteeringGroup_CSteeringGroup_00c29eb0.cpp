// CSoundEventGroup::~CSoundEventGroup() -- the group's empty destructor: VC7.1 still re-installs the group vtable (0x012B40A4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29EB0, 7 bytes: mov dword ptr [ecx],12B40A4h ; ret
// Naming (sweep1, 2026-10-25): was landed as `Ctor_SetVtable_012b40a4` (a descriptive placeholder on a struct T);
//   descriptive (no PDB covers this library). FINDINGS chunk 436: it is the CSoundEventGroup destructor -- the element
//   destructor that `new CSoundEventGroup[count]` hands to `eh vector constructor iterator` at 0x00C240AE together with the
//   landed constructor 0x00C29F50 (`push 0x00C29EB0 ; push 0x00C29F50 ; push count ; push 0Ch`); its other references are
//   0x00C22D22 / 0x00C22D4A / 0x00C24261 (the array's delete[] paths). Model: agent436's CSoundEventGroup (vtable
//   0x012B40A4: slot 0 GetIndexSlot 0x00C29FA0, slot 1 ForEachMember 0x00C29D00).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29eb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CSoundEventGroup@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: Element type follows the shared libpk header, stride and paired allocator callbacks. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

CSoundEventGroup::~CSoundEventGroup() {}
