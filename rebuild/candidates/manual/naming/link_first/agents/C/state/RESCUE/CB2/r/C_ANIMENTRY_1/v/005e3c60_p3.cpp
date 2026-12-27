#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
struct P { unsigned long first; CAnimationEntry second; P() : first(0), second() { } };
template<> void std::vector<P>::resize(unsigned int, const P&);
template void std::vector<P>::resize(unsigned int);
