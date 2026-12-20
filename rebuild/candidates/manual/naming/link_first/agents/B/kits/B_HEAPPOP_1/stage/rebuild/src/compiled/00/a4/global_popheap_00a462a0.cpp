// std::__pop_heap(C3DSkeletalBoneMorph* first, C3DSkeletalBoneMorph* last, C3DSkeletalBoneMorph* result, C3DSkeletalBoneMorph val, bool (__fastcall* comp)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&), int*) -- SGI pop_heap core for a heap of bone morphs: *result = *first, then sift `val` down from the root
// Leaf: ??$__pop_heap@PAVC3DSkeletalBoneMorph@@V1@P6I_NABV1@0@ZH@std@@YIXPAVC3DSkeletalBoneMorph@@00V1@P6I_NABV1@2@ZPAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A462A0, length 141 bytes, `__fastcall` (first/last in ecx/edx, `ret 20h`: result, the
//   0x14-byte value, the comparator function pointer and the distance pointer on the stack).
// Identity: STLport 4.6 _heap.c __pop_heap over C3DSkeletalBoneMorph* with the CompareCRCs-shaped `__fastcall` comparator pointer, spelt as
//   its callers __partial_sort 0x00A46940 and sort_heap 0x00A466F0 bind it. Callee: __adjust_heap 0x00A46040 (out of line, the spelling
//   __make_heap 0x00A46350 binds). The manifest's "CFlammableDef::operator=" is propagated and wrong.
// Layout: engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30; Ego_r.pdb / FableWin.pdb, 20 bytes:
//   BoneName CCharString +0, BoneNameCRC +4, Scaling C3DVector +8) with its implicit copy / assignment (CCharString copy 0x0099EC30,
//   operator= 0x0099EFB0, dtor 0x0099EAE0 from fable_string.h); stlport/fable_containers.h FABLE_RETAIL_STLP_HEAP body (out-of-line
//   __fastcall __pop_heap over the declared __adjust_heap), the form of the landed CAnimationEntry instance 0x005E21F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_HEAP
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DSkeletalMorph.h"

template void std::__pop_heap(C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph,
    bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&), int*);
