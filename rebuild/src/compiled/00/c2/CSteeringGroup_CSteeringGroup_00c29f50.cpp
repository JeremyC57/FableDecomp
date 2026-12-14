// CSoundEventGroup::CSoundEventGroup() -- steering-group constructor: install the group vtable (0x012B40A4), index word -1 (not placed), no members
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29F50, length 32 bytes (23 + int3 padding), __fastcall, returns `this`.
// Reference: the only use is the `eh vector constructor iterator` call at 0x00C240AE (`push 0x00C29EB0 ; push 0x00C29F50 ;
//   push count ; push 0Ch`): `new CSoundEventGroup[count]` (12-byte elements, the count word stored before the array), with the
//   destructor @ 0x00C29EB0 (a bare vtable store: the class declares an empty destructor) as the element destructor.
// Identity: the vtable 0x012B40A4 is the group's: slot 0 @ 0x00C29FA0 returns &m_index, slot 1 @ 0x00C29D00 forwards a call
//   to every member (the +0x08 list linked through the agents' +0x34), and AddAgent @ 0x00C29EC0 / RemoveAgent @ 0x00C29EE0
//   (this chunk) maintain the same list. No PDB covers the AI steering library: the names are descriptive.
// Shape: the vptr store first, then the members in declaration order through eax (= this, the return value).
// Label correction: the catalog's `Ctor_Init_012b40a4` is descriptive.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29f50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
