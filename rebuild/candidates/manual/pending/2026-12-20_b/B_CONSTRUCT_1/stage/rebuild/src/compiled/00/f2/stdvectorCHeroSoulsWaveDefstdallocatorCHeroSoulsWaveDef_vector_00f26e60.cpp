// std::vector<CHeroSoulsWaveDef>::vector(const vector&) -- STLport 4.6: allocate x.size() elements, then copy-construct each one
// Leaf: ??0?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F26E60, length 93 bytes.
// Identity: called by 0x00F26DB0 and 0x00F35780; the element copy 0x00F26F00 is _Construct<CHeroSoulsWaveDef>, which stores the class vtable 0x012FB498.
// Callees: the vector base constructor 0x00F26EC0 (zero the three pointers, allocate n elements, set first / last / end),
//   _Construct 0x00F26F00 (/Gr __fastcall: destination in ecx, source in edx; out of line).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "engine/CHeroSoulsWaveDef.h"
template std::vector<CHeroSoulsWaveDef>::vector(const std::vector<CHeroSoulsWaveDef>&);
