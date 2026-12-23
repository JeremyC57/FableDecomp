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
struct CFalseType {CFalseType(){}};
struct CEnginePrimitiveHandleVector {
 CEnginePrimitiveHandle* First;CEnginePrimitiveHandle* Last;CEnginePrimitiveHandle* End;
 void InsertOverflow(CEnginePrimitiveHandle*,const CEnginePrimitiveHandle&,const CFalseType&,unsigned long,bool); //004413c0
 void AppendDefault();
};
#include <new>
void CEnginePrimitiveHandleVector::AppendDefault()
{
 CEnginePrimitiveHandle value;
 if(Last!=End){if(Last)new(Last) CEnginePrimitiveHandle(value);++Last;}
 else InsertOverflow(Last,value,CFalseType(),1,true);
}