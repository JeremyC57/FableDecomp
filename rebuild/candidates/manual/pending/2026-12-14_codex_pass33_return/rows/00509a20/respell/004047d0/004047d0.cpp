// Flags: /O2 /Oy /W3
// Leaf: ??_GCStringParser@@UAEPAXI@Z
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_DEFAULTCTOR
#include <new>
#include "engine/CStringParser.h"
namespace {
template<class T> void construct(void* storage) { new(storage) T(); }
template void construct<CStringParser>(void*);
template<class T> void destroy(T* p){p->T::~T();}template void destroy<CStringParser>(CStringParser*);
}
