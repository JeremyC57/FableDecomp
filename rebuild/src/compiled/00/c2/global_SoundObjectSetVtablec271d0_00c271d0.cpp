// Destructor of a polymorphic class with no members to release: MSVC still
// re-installs the vptr (`mov dword ptr [ecx], offset vftable`). The vtable
// address is a data relocation. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c271d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CCodaPlayback@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: Element type follows the shared libpk header, stride and paired allocator callbacks. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

CCodaPlayback::~CCodaPlayback() {}
