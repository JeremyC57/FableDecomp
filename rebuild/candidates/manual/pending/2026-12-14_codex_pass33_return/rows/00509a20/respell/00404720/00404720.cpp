// Leaf: ??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z
// Flags: /O2 /W3 /Oy
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_LIST
#include <new>
#include "engine/CStringParser.h"
namespace {
template<class T> void construct(void* storage,const CCharString& text,void (__fastcall* callback)(const CCharString&),const CCharString& filename,long line) {
    new(storage)T(text,callback,filename,line);
}
template void construct<CStringParser>(void* storage,const CCharString& text,void (__fastcall* callback)(const CCharString&),const CCharString& filename,long line);

template<class T> void destroy(T* object) { object->T::~T(); }
template void destroy<CStringParser>(CStringParser*);
}
