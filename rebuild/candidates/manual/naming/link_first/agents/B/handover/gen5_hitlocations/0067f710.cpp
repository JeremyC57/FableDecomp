// NHitLocations::CPhysicalPrimitiveSphere::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCPhysicalPrimitiveSphere@NHitLocations@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067F710, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0125B9FC, RTTI .?AVCPhysicalPrimitiveSphere@NHitLocations@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb (FableWin.pdb has the ??_E alias).
//   RTTI bases: .?AVCPhysicalPrimitiveBase@NHitLocations@@.
// Shape: only CPhysicalPrimitiveBase has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0125B97C; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit OWNNAMES_DELDTOR_1): the self was ??_GCPhysicalPrimitiveBase@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; never called.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_IMPLICIT_DTOR
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace {
// Fidelity: scaffolding, not retail.
void EmitSphereDeletingDestructor(const NHitLocations::CPhysicalPrimitiveSphere* p)
{
    delete new NHitLocations::CPhysicalPrimitiveSphere(*p);
}
}
