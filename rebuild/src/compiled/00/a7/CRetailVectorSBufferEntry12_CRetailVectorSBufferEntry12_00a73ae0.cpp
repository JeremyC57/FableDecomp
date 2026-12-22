// CArray<CArray<C2DLineF> >::~CArray() -- free each inner array, then the outer one
// Leaf: ??1?$CArray@V?$CArray@VC2DLineF@@@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A73AE0, 57 bytes, thiscall, speed mode.
// Identity: called only by CPhysicsMesh::~CPhysicsMesh 0x00A6D550, which names it.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE // retail expands both vector destructors here
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/C2DLineF.h"

typedef CArray<CArray<C2DLineF> > TLineArrays;
namespace {   // Fidelity: scaffolding, not retail (emits the implicit destructor as this row's COMDAT)
void EmitLineArraysDestructor(TLineArrays* p)
{
    p->TLineArrays::~TLineArrays();
}
}
