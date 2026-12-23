// CEnginePrimitiveHandleVector::AppendDefault -- append a default handle with placement-copy or004413c0 overflow helper. Retail005ed940 complete181bytes+11int3. OriginalAddPrimitive label is propagated; shared persistent headers and genuine polymorphic lifetime model from00443f90. Handles8bytes. Copy construction increments refcount; default temporary cleanup notifies last-reference before rereading its current pointee. Flags[].
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#pragma optimize("t",on)
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("",on)
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
#ifdef _MSC_VER
#include "engine/CEnginePersistentPrimitiveBase.h"
#include "engine/CIVCountedPointeeBase.h"
#endif
class CEnginePrimitiveHandle;
struct CPersistentPrimitiveMethods {
 virtual ~CPersistentPrimitiveMethods();
 virtual void Delete()const;
 virtual void ReservedSlot2();
 virtual void NotifyReleased(const CEnginePrimitiveHandle&);
 unsigned long IVRefCount;
 long Type;
 FABLE_FORCEINLINE unsigned long RemoveReference(){return --IVRefCount;}
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct CHandlePointer {
 CPersistentPrimitiveMethods* Object;
 CHandlePointer():Object(0){}
 CHandlePointer(const CHandlePointer& p):Object(p.Object){if(Object)++Object->IVRefCount;}
 FABLE_FORCEINLINE ~CHandlePointer(){if(Object){CPersistentPrimitiveMethods* p=Object;if(!p->RemoveReference())p->Delete();}Object=0;}
};
class CEnginePrimitiveHandle:public CBaseClass { public:
 CHandlePointer Data;
 CEnginePrimitiveHandle():CBaseClass(),Data(){}
 FABLE_FORCEINLINE virtual ~CEnginePrimitiveHandle(){if(Data.Object && Data.Object->IVRefCount==1)Data.Object->NotifyReleased(*this);}
};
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