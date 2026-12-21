// std::sort_heap(C3DSkeletalBoneMorph* first, C3DSkeletalBoneMorph* last, bool (__fastcall* comp)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&)) -- SGI sort_heap over bone morphs ordered by a __fastcall compare function: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAVC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@0P6I_NABV1@1@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A466F0, length 145 bytes (+ int3 padding), `__fastcall` (first/last in ecx/edx, `ret 4`).
// Identity: STLport 4.6 _heap.c sort_heap over C3DSkeletalBoneMorph*, spelt as FableWin.pdb names it
//   (??$sort_heap@PAVC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@...) and as its caller __partial_sort 0x00A46940 binds it. The catalog label
//   `_Sort_heap<pair<unsigned long,CRandomAppearanceMorph::CTextureMorph>*,...>` is propagated over the byte-identical skeleton.
// Callees: __pop_heap 0x00A462A0 (out of line, `ret 20h`), CCharString copy constructor 0x0099EC30 (the by-value element).
// Layout: engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30) + fable_string.h; the body is
//   stlport/fable_containers.h FABLE_RETAIL_STLP_SORT_HEAP_BODY (pop_heap / __pop_heap_aux inline) with FABLE_RETAIL_STLP_HEAP's
//   out-of-line __fastcall __pop_heap, the form of the landed CAnimationEntry instance 0x005E2FB0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DSkeletalMorph.h"

template void std::sort_heap(C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*, bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&));
