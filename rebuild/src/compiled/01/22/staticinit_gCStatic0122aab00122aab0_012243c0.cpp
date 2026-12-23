// `dynamic initializer for 'CPhysicsMesh::SingleInstanceCollisionSet'' (0x013D2D1C): the constructor folds to static zero data, then registers the
//   destructor thunk 0x0122AAB0 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012243C0, 12 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer; 0x00A6CBB0 binds it.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x0122AAB0. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CPHYSICSMESH_SINGLEINSTANCECOLLISIONSET
#include "engine/CPhysicsMesh.h"

std::vector<long> CPhysicsMesh::SingleInstanceCollisionSet;   // 0x013D2D1C
