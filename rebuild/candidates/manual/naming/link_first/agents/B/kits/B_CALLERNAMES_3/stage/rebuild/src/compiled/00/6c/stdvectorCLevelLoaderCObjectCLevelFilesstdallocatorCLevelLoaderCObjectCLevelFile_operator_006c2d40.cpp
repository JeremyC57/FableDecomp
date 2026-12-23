// std::vector<CLevelLoader::CObject::CLevelFiles>::operator=(const vector&) -- STLport 4.6
// Leaf: ??4?$vector@VCLevelFiles@CObject@CLevelLoader@@V?$allocator@VCLevelFiles@CObject@CLevelLoader@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C2D40. Callees: __uninitialized_copy 0x006C2AA0, __copy 0x006C2B10, _Destroy 0x00518B80, _M_clear 0x005196A0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelLoader.h"

template std::vector<CLevelLoader::CObject::CLevelFiles>& std::vector<CLevelLoader::CObject::CLevelFiles>::operator=(const std::vector<CLevelLoader::CObject::CLevelFiles>&);
