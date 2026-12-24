// std::vector<CTextureManagerPoolInfo>::_M_insert_overflow(CTextureManagerPoolInfo* position, const CTextureManagerPoolInfo& x, const __false_type&,
//   unsigned int fill_len, bool atend) -- STLport 4.6 grow and insert: allocates old + max(old, fill_len) elements, copies the parts round the new ones, frees the old block
// Leaf: ?_M_insert_overflow@?$vector@VCTextureManagerPoolInfo@@V?$allocator@VCTextureManagerPoolInfo@@@std@@@std@@IAEXPAVCTextureManagerPoolInfo@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3EA70, 232 bytes, thiscall, `ret 14h`.
// Identity: element size 20 (the multiply by 0x66666667); called from 0x00B3DAD4, 0x00B3DB48, 0x00B3DBB0 and from CEngineResourceManager's constructor (0x00B3EC74).
// Calls: malloc 0x00BFEA0E, free 0x00BFEA14, std::__uninitialized_copy 0x00B3E340, std::__uninitialized_fill_n 0x00B3E390.
// TU: a pick-any COMDAT of every object that instantiates it. This file instantiates it, the sized constructor of the
//   vector 0x00B3E920 and with them 0x00B3E340 and 0x00B3E390, from engine/CTextureManager.h and the shared STLport header.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTUREMANAGER_INITIALISE
extern "C" void* __cdecl malloc(unsigned int size);         // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
#include "engine/CTextureManager.h"

template void std::vector<CTextureManagerPoolInfo>::_M_insert_overflow(CTextureManagerPoolInfo*, const CTextureManagerPoolInfo&, const std::__false_type&, unsigned int, bool);
template std::vector<CTextureManagerPoolInfo>::vector(unsigned int);
