// Flags: /O2 /Oy /W3
// Leaf: ??4?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "fable_compiler.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
template<> void FABLE_FASTCALL _Destroy<CEngineTextureMorph*>(CEngineTextureMorph*,CEngineTextureMorph*);
template<> CEngineTextureMorph* FABLE_FASTCALL __uninitialized_copy(const CEngineTextureMorph*, const CEngineTextureMorph*, CEngineTextureMorph*, const __false_type&);
template<> CEngineTextureMorph* FABLE_FASTCALL __copy(const CEngineTextureMorph*, const CEngineTextureMorph*, CEngineTextureMorph*, const random_access_iterator_tag&, int*);
}
template std::vector<CEngineTextureMorph>& std::vector<CEngineTextureMorph>::operator=(const std::vector<CEngineTextureMorph>&);
