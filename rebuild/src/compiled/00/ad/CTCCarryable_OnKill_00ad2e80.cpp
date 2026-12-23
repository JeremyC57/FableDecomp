// std::map<unsigned long, float>::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() expanded (erase the tree, reset the header, zero the count)
// Leaf: ?clear@?$map@KMU?$less@K@std@@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD2E80, 51 bytes, speed TU; unreferenced (no landed row and no table line binds it).
// Identity: both 51-byte clear bodies 0x00AD22C0 and 0x00AD2E80 call 0x00AD14E0, the _M_erase of the std::map<unsigned long, float> tree
//   (COptimisedVertex::Groups); they differ only in that call's displacement.
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x00AD22C0 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree). Was the stand-in free function CTCCarryable_OnKill over a local model.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00AD14E0
#include "stlport/fable_map.h"

template void std::map<unsigned long, float>::clear();
