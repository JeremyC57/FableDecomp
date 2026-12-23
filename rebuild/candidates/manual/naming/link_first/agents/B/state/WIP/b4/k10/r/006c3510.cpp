// std::_Destroy<C3DSkeletalBoneMorph*>(first, last) -- STLport 4.6: destroy the 20-byte elements of [first, last), each led by a CCharString
// Leaf: ??$_Destroy@PAVC3DSkeletalBoneMorph@@@std@@YIXPAVC3DSkeletalBoneMorph@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C3510, 33 bytes, `__fastcall` (first in ecx, last in edx), `ret`
// Identity: its only caller, vector<C3DSkeletalBoneMorph>::operator= 0x00A46790, binds this name here.
// Callees: ~CCharString 0x0099EAE0 on the first member; the other 16 bytes need no destruction.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x009F6720.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
#include "stlport/fable_containers.h"

template void __fastcall std::_Destroy<C3DSkeletalBoneMorph*>(C3DSkeletalBoneMorph*, C3DSkeletalBoneMorph*);
