// std::__uninitialized_copy(first, last, result, tag) -- Copy-construct records into uninitialized storage.
// Leaf: ??$__uninitialized_copy@PAVCEngineTextureMorph@@PAV1@@std@@YIPAVCEngineTextureMorph@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Inline-budget: noinline and inline_depth(2) of _ENGINE_MORPH_GROWTH_PASS33 -- the growth path calls 0x006CB0D0 / 0x006CB170, and these expand the blend allocation.
#define FABLE_RETAIL_ENGINE_MORPH_GROWTH_PASS33   // 0x005BB346, 0x005BAF28 and the element copy are size code; holds this row's text
#include <new>
#include "engine/CEngineTextureMorph.h"
namespace std {
template CEngineTextureMorph* __fastcall __uninitialized_copy<CEngineTextureMorph*,CEngineTextureMorph*>(CEngineTextureMorph*,CEngineTextureMorph*,CEngineTextureMorph*,const __false_type&);
}