// CCoda2DSource::`scalar deleting destructor'(unsigned int flags) -- destroy one 2D source, then free it through the class operator delete for flag 1
// Leaf: ??_GCCoda2DSource@@UAEPAXI@Z
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator delete
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODA2DSOURCE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
#include <new>
#include "engine/CCoda2DSource.h"
namespace {
void CopySource(const CCoda2DSource& other, void* p) { ::new (p) CCoda2DSource(other); }
}
