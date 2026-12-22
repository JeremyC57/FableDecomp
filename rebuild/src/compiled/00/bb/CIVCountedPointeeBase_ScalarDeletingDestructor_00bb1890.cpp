// CEngineInternalPrimitive2DClockSprite::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCEngineInternalPrimitive2DClockSprite@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB1890, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x012A5534, RTTI .?AVCEngineInternalPrimitive2DClockSprite@@, the only RTTI class table that points here; the spelling is in FableWin.pdb.
//   RTTI bases: .?AVCEngineInternalPrimitiveBase@@, .?AVCEnginePersistentPrimitiveBase@@, .?AVCIVCountedPointeeBase@@.
// Shape: only CIVCountedPointeeBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x012354D0; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_2): the self was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes; the opt-in FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29 makes the two primitive bases' destructors inline, as
//   this row proves. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; it is never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE_VIRTUAL_MODEL
#include "engine/CEngineInternalPrimitive2DClockSprite.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CEngineInternalPrimitive2DClockSprite& other)
{
    return new CEngineInternalPrimitive2DClockSprite(other);
}
}
