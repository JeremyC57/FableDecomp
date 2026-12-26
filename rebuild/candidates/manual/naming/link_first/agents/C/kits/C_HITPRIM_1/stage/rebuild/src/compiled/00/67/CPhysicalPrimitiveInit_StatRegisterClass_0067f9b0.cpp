// CPhysicalPrimitiveInit::StatRegisterClass() -- put one empty sphere, cylinder and mesh primitive into the list of prototypes
// Leaf: ?StatRegisterClass@CPhysicalPrimitiveInit@@SIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F9B0, 520 bytes.
// Name and access: both PDBs. Called once, from 0x0044E911.
// Callees: operator new 0x00BFEA1A, vector<CCountedPointer<CPhysicalPrimitiveBase> >::_M_insert_overflow 0x0067FF30 (the growth path of push_back),
//   operator delete 0x00BFE9BC; CCountedPointer<CPhysicalPrimitiveBase>::DeleteData 0x0067F650 is stored, not called.
// Global: CPhysicalPrimitiveInit::RegisteredPrimitives 0x013BA888.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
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
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"
#include "engine/CPhysicalPrimitiveInit.h"

void __fastcall CPhysicalPrimitiveInit::StatRegisterClass()
{
    RegisteredPrimitives.push_back(CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>(new NHitLocations::CPhysicalPrimitiveSphere));
    RegisteredPrimitives.push_back(CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>(new NHitLocations::CPhysicalPrimitiveCylinder));
    RegisteredPrimitives.push_back(CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>(new NHitLocations::CPhysicalPrimitiveMesh));
}
