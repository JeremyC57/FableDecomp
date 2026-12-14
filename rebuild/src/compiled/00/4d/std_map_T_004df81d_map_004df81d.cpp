// std::map<T_004df81d>::map() -- STLport map default constructor (Compare() and allocator() temporaries passed to _Rb_tree(comp, alloc) @ 0x004DD19A); kept as the landed by-value method shape returning this
// Renamed (fistp2, 2026-10-24) from CDisplayManager::CopyBackBufferToTexture @ 00/4d/CDisplayManager_CopyBackBufferToTexture_004df81d.cpp: map/set default constructor: two empty temporaries (the Compare and the allocator) are built in one reused [ebp-1] slot and passed by reference to the two-argument tree constructor @ 0x004DD19A (whose body is _Rb_tree(comp, alloc): _Rb_tree_base(alloc) then size = 0, head colour/parent cleared, left/right self-linked); the CDisplayManager::CopyBackBufferToTexture label is propagated nonsense (no display manager, no texture); key/value types not recoverable from the bytes
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CDisplayManager::CopyBackBufferToTexture @ 0x004df7ff
//   __fastcall CTexture* (CDisplayManager*)
//   
//   The retail body forms two 1-byte stack temporaries in disjoint lifetimes
//   (so both reuse the same [ebp-1] slot), takes the address of each, passes
//   the pair to a __fastcall member helper (call 0x004dd12f), keeps `this` in a
//   callee-saved register (esi) across the call, and returns `this` cast to
//   CTexture*. VC7.1 emits two separate `lea eax,[ebp-1]` because the two temps
//   are distinct source objects that happen to share the reused slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004df81d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$map@PAVCComponent@NUISystem@@JU?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; }
template std::map<NUISystem::CComponent*,long>::map();
