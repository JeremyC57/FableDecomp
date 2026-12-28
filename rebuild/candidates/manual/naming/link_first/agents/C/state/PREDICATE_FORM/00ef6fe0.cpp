class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
namespace NScript {
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;
typedef CPredicate_And<CPredicate_And2, CIsThingAlive> CPredicate_And3;
typedef CPredicate_And<CPredicate_And3, CIsThingAlive> CPredicate_And4;
typedef CPredicate_And<CPredicate_And4, CIsThingAlive> CPredicate_And5;
namespace {
template <class T> T* MakeCopy(const T& other)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return new T(other);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
template <class T> void End(T& predicate) { predicate.T::~T(); }
template void End(CPredicate_And4&);
template CPredicate_And4* MakeCopy(const CPredicate_And4&);
}
}
