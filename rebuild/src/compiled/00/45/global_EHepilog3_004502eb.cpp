// Store the SECOND stack argument at this+0 and return `this`; the first is
// unused. __fastcall this=ecx (ret 8).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004502eb (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$_STLP_alloc_proxy@PAKKV?$allocator@K@std@@@std@@QAE@ABV?$allocator@K@1@PAK@Z
// Flags: /O2 /Oy /W3
// Size mode: 0x004502EB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "stlport/fable_containers.h"

template std::_STLP_alloc_proxy<unsigned long*, unsigned long, std::allocator<unsigned long> >::
    _STLP_alloc_proxy(const std::allocator<unsigned long>&, unsigned long*);
