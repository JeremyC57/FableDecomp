// `dynamic initializer for 'CTCBase::RegisteredTCs'' -- the thing-component registry has nothing to construct at run time; registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E000, oracle length 12 bytes: `push 1229270h ; call 0x004012BC ; pop ecx ; ret`.
// Identity: Ego_r.pdb and FableWin.pdb name CTCBase::RegisteredTCs with its `dynamic initializer`; the atexit thunk 0x01229270 destroys the object at 0x013BA89C with the
//   vector destructor 0x00687180, the one of the registry's pairs. Was the 1-byte stand-in g_CStatic_00687180_013ba89c (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
// Shape: the definition of the static member; the vector's zero words are static data, so only the atexit registration is left.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CTCBase.h"

// The destructor of the registry's vector is a function of its own, the landed row 0x00687180: declared here, not instantiated a second time.
namespace std {
template <> vector<pair<CCharString, CTCBase::CRegisteredTCInfo>, allocator<pair<CCharString, CTCBase::CRegisteredTCInfo> > >::~vector();
}

CVectorMap<CCharString, CTCBase::CRegisteredTCInfo> CTCBase::RegisteredTCs;     // 0x013BA89C
