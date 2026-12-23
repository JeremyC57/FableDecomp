// `dynamic initializer for 'CIPhysicsFacesSegmentBase::LastSearchIndex'' (0x013D2D48): the constructor folds to static zero data, then registers the
//   destructor thunk 0x0122AAF0 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224420, 12 bytes
// Name of the static: Ego_d exact protected static; Ego_r dynamic initializer; 0x00A86EA0 grows it.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x0122AAF0. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#include "engine/CIPhysicsFacesSegmentBase.h"

CArray<long> CIPhysicsFacesSegmentBase::LastSearchIndex;   // 0x013D2D48
