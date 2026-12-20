// std::__copy(const C3DSkeletalBoneMorph* first, last, C3DSkeletalBoneMorph* result, const random_access_iterator_tag&, int*) -- STLport random-access copy: assign n bone morphs forward
// Leaf: ??$__copy@PBVC3DSkeletalBoneMorph@@PAV1@H@std@@YIPAVC3DSkeletalBoneMorph@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A45990, `__fastcall`. Spelt as its caller vector<C3DSkeletalBoneMorph>::operator= 0x00A46790 (Ego_r.pdb name) binds it
//   (was the row-local stand-in Copy_NamedRecord20_00a45990). Element: engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30;
//   Ego_r.pdb / FableWin.pdb, 20 bytes) with its implicit assignment (CCharString::operator= 0x0099EFB0 from fable_string.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DSkeletalMorph.h"

template C3DSkeletalBoneMorph* std::__copy(const C3DSkeletalBoneMorph*, const C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*, const std::random_access_iterator_tag&, int*);
