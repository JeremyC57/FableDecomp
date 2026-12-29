// Leaf: ??0?$_STLP_alloc_proxy@PA_N_NV?$allocator@_N@std@@@std@@QAE@ABV?$allocator@_N@1@PA_N@Z
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?Init@T@@QAEPAU1@HH@Z to
//   ??0?$_STLP_alloc_proxy@PA_N_NV?$allocator@_N@std@@@std@@QAE@ABV?$allocator@_N@1@PA_N@Z, the STLport 4.6.2 member spelling over the
//   element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed caller(s) already
//   bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade MATCH at HEAD probe);
//   the row-local model is retired.
// Store the SECOND stack argument at this+0 and return `this`; the first is
// unused. __fastcall this=ecx (ret 8).
// Size mode: 0x0045036F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0045036F is.
template std::_STLP_alloc_proxy<bool*, bool, std::allocator<bool> >::_STLP_alloc_proxy(std::allocator<bool> const&, bool*);
