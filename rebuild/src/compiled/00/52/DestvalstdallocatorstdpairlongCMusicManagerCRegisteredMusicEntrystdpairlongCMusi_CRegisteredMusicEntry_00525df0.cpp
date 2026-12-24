// CThingTypeInit::~CThingTypeInit() -- the compiler-generated destructor: destroys the definition class type, then the name of the CClassTypeInit base
// Leaf: ??1CThingTypeInit@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00525DF0; no vftable store.
// Name: the only class of Ego_r.pdb whose strings stand at exactly +0x0C and +0x14; 0x00525E60 beside it is size() of a vector of 0x18-byte elements.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThingTypeInit.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CThingTypeInit TDestroyed;
void EmitDestructor_00525df0(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
