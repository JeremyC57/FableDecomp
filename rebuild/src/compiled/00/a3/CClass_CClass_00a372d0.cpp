// CClass::CClass(CClassFactory&, unsigned long, bool) -- base CBaseObject(), own vtable, Type = (unsigned char)type, then
// factory.RegisterAllocatedClass(*this, type, local)
// Leaf: ??0CClass@@QAE@AAVCClassFactory@@K_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A372D0, length 43 bytes, `ret 0Ch`. CClass vtable 0x0129CF60.
// Name: Ego_r.pdb + FableWin.pdb ??0CClass@@QAE@AAVCClassFactory@@K_N@Z (public; Ego_r 0x00B76B50, between RegisterAllocatedClass
//   0x00B76980 and MoveAllocatedClassInLists 0x00B76BB0 = retail 0x00A371F0 / 0x00A37300). Declared by engine/CClass.h
//   FABLE_RETAIL_CCLASS_CTOR (agent BEH14, staged for rsC).
// Callees: CBaseObject::CBaseObject (CBaseIntelligentPointer @ 0x0099A380), ?RegisterAllocatedClass@CClassFactory@@IAEXAAVCClass@@J_N@Z
//   @ 0x00A371F0 (protected; engine/CClassFactory.h FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS: the friend CClass and the call).
// Agent BEH15 port (R522-7): the row-local stand-ins CClass_Calls / CClassFactory_Calls and the made-up self spelling
//   ??0CClass_Calls@@QAE@PAUCClassFactory_Calls@@K_N@Z are gone; the shared engine/CClass.h / engine/CClassFactory.h model the class.
// Shape: the vtable and Type stores are scheduled between the argument pushes; the two list positions are left to the register call.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS
#include "engine/CClass.h"
#include "engine/CClassFactory.h"

CClass::CClass(CClassFactory& factory, unsigned long type, bool local)
    : CBaseObject()
    , Type((unsigned char)type)
{
    factory.RegisterAllocatedClass(*this, type, local);
}
