// std::__median<C3DSkeletalBoneMorph, bool (__fastcall*)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&)>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three by the function comp
// Leaf: ??$__median@VC3DSkeletalBoneMorph@@P6I_NABV1@0@Z@std@@YIABVC3DSkeletalBoneMorph@@ABV1@00P6I_N00@Z@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A45A10, 89 bytes, fastcall, `ret 8`; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport). The element from its place: lib_3d_skeletal_morph.obj, where the landed sort helpers 0x00A45B00 to 0x00A46E00 around it work on C3DSkeletalBoneMorph
//   with a comparator of this type. It had a made-up element type before.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

typedef bool (__fastcall* TBoneMorphCompare)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&);
template const C3DSkeletalBoneMorph& __fastcall std::__median(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, TBoneMorphCompare);
