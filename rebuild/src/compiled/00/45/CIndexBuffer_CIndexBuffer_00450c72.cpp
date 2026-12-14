// Zero the first 3 dword members and return `this`. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00450c72 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$vector@KV?$allocator@K@std@@@std@@QAE@ABV?$allocator@K@1@@Z
// Flags: /O2 /Oy /W3
// The Bandit quest constructs its empty KilledCreatures vector with a temporary allocator.
#include "stlport/fable_containers.h"

template std::vector<unsigned long>::vector(const std::allocator<unsigned long>&);
