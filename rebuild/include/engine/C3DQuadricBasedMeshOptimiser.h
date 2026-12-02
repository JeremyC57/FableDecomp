#ifndef FABLE_ENGINE_C3DQUADRICBASEDMESHOPTIMISER_H
#define FABLE_ENGINE_C3DQUADRICBASEDMESHOPTIMISER_H
#include "engine/CBaseClassNonCopyable.h"
template<class T> class CCountedPointer;
class C3DMeshFile;
class C3DOptimisedMeshBase;
// Both original PDBs identify this member. The donor reports a four-byte base and no fields.
class C3DQuadricBasedMeshOptimiser : public CBaseClassNonCopyable {
public:
    CCountedPointer<C3DOptimisedMeshBase> BeginOptimisation(C3DMeshFile&, float);
};
#endif
