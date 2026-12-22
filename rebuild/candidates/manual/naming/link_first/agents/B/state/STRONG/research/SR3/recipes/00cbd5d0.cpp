// Leaf: ?Insert@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CActiveEntityScriptBase;
typedef CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TMap;
template void TMap::Insert(const unsigned __int64&, const CCountedPointer<CActiveEntityScriptBase>&);
