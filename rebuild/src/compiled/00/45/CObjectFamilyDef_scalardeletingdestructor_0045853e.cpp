// CObjectFamilyDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CObjectFamilyDef 0x0045855A, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCObjectFamilyDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045853E, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01234A84 (RTTI .?AVCObjectFamilyDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCObjectFamilyDefDeletingDestructor(const CObjectFamilyDef* p)
{
    delete new CObjectFamilyDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
