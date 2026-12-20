// std::__adjust_heap(C3DSkeletalBoneMorph* first, int holeIndex, int len, C3DSkeletalBoneMorph val, bool (__fastcall* comp)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&)) -- SGI heap sift-down: move the larger child up to the hole until the bottom, then __push_heap val back up from there
// Flags: /O2 /Oy /Gr
// Leaf: ??$__adjust_heap@PAVC3DSkeletalBoneMorph@@HV1@P6I_NABV1@0@Z@std@@YIXPAVC3DSkeletalBoneMorph@@HHV1@P6I_NABV1@2@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A46040, 251 bytes, `__fastcall` (/Gr TU): first in ecx, holeIndex in edx.
// Identity: STLport 4.6 _heap.c __adjust_heap over C3DSkeletalBoneMorph* with the CompareCRCs-shaped `__fastcall` comparator
//   pointer; spelt as its caller __make_heap 0x00A46350 binds it. Callee: __push_heap 0x00A45BC0 (out of line).
// Layout: engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30; Ego_r.pdb / FableWin.pdb, 20 bytes:
//   BoneName CCharString +0, BoneNameCRC +4, Scaling C3DVector +8) with its implicit copy / assignment (CCharString copy 0x0099EC30,
//   operator= 0x0099EFB0, dtor 0x0099EAE0 from fable_string.h); stlport/fable_containers.h FABLE_RETAIL_STLP_DECAL_HEAP bodies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DSkeletalMorph.h"

template void std::__adjust_heap(C3DSkeletalBoneMorph*, int, int, C3DSkeletalBoneMorph, bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&));
