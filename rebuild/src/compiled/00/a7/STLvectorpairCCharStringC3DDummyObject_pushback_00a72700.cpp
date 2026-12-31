// std::vector<pair<CCharString,C3DDummyObject>>::push_back(const pair<CCharString,C3DDummyObject>& x) -- append one named dummy object: copy-construct it at the end when there is room, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@VC3DDummyObject@@@std@@V?$allocator@U?$pair@VCCharString@@VC3DDummyObject@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VC3DDummyObject@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A72700, 86 bytes, thiscall `ret 4`.
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (the in-place pair copy), vector::
//   _M_insert_overflow 0x00A720E0 (thiscall: position, x, the __false_type tag by reference, fill count 1, at-end
//   true; `ret 14h`).
// Identity: the manifest's "Vector_PushBack_CCharString" is descriptive. The 56-byte element (the `add 38h` step and
//   the 13-dword `rep movsd` of the C3DDummyObject after the name) is pair<CCharString, C3DDummyObject>, the entry of
//   CPhysicsMesh::DummyObjects (CVectorMap's 12-byte STLport vector at +4).
// Shape: STLport 4.6 `if (_M_finish != _M_end_of_storage._M_data) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- _Construct's placement new is the nothrow
//   STLport one (null-tested); the empty tag temporary is homed in x's argument slot once x is in ecx.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
#include "stlport/fable_containers.h"

template void std::vector<std::pair<CCharString, C3DDummyObject> >::push_back(const std::pair<CCharString, C3DDummyObject>&);
