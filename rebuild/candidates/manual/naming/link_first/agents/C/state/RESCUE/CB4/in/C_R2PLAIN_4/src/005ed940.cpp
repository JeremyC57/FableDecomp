// CEnginePrimitiveHandleVector::AppendDefault -- append a default handle with placement-copy or004413c0 overflow helper. Retail005ed940 complete181bytes+11int3. OriginalAddPrimitive label is propagated; shared persistent headers and genuine polymorphic lifetime model from00443f90. Handles8bytes. Copy construction increments refcount; default temporary cleanup notifies last-reference before rereading its current pointee. Flags[].
// Leaf: ?AppendDefault@CEnginePrimitiveHandleVector@@QAEXXZ
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"

namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> class vector;
template <> class vector<CEnginePrimitiveHandle> {
public:
    void _M_insert_overflow(CEnginePrimitiveHandle*, const CEnginePrimitiveHandle&, const __false_type&, unsigned int, bool);
};
}
struct CEnginePrimitiveHandleVector {
 CEnginePrimitiveHandle* First;CEnginePrimitiveHandle* Last;CEnginePrimitiveHandle* End;
 //004413c0
 void AppendDefault();
};
#include <new>
void CEnginePrimitiveHandleVector::AppendDefault()
{
 CEnginePrimitiveHandle value;
 if(Last!=End){if(Last)new(Last) CEnginePrimitiveHandle(value);++Last;}
 else ((std::vector<CEnginePrimitiveHandle>*)this)->_M_insert_overflow(Last,value,std::__false_type(),1,true);
}
