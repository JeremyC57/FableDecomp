// CDegradableDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CDegradableDef 0x0045460A, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCDegradableDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004545EE, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01232D1C (RTTI .?AVCDegradableDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDegradableDef.h"
namespace {
// Fidelity: scaffolding, not retail: the copy below also needs the vftable of the base CSubDefClassBase. Naming the base's copy here, before the size pragma,
// gives its deleting destructor the speed setting of its home 0x0044F620. Never called.
struct __declspec(novtable) SpeedModeBase : CSubDefClassBase {
    SpeedModeBase(const SpeedModeBase& other);
};
SpeedModeBase::SpeedModeBase(const SpeedModeBase& other) : CSubDefClassBase(other)
{
}
}
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCDegradableDefDeletingDestructor(const CDegradableDef* p)
{
    delete new CDegradableDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
