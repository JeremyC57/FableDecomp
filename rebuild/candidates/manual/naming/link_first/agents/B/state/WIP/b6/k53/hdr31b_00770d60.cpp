// std::vector<list<CWeaponTrailEntry> >::resize(unsigned int new_size) -- STLport resize of the per-weapon trail-list vector: build an empty list, then erase the surplus lists or append copies of the empty list up to new_size
// Leaf: ?resize@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770D60, 112 bytes, thiscall `ret 4`.
// Callees: malloc @ 0x00BFEA0E (the default list's 0x24-byte sentinel), vector::erase(iterator, iterator) @ 0x00770790,
//   vector::_M_fill_insert(iterator, size_type, const list&) @ 0x00770990, list::~list() @ 0x004DB5BB (the ICF-shared
//   STLport list destructor labelled CActiveFile::OnReadFinished).
// Caller: 0x0076EEC5 (CTCWeaponTrail: sizes Trail to the trail count). Element: the 4-byte STLport
//   list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> of CTCWeaponTrail::Trail.
// Label correction: catalogued as `LinkedList_Phoneme_Insert`; the body is STLport `vector<list<..> >::resize(n)`.
// Shape: STLport 4.x `resize(n) { resize(n, _Tp()); }` over `resize(n, x) { if (n < size()) erase(begin() + n, end());
//   else insert(end(), n - size(), x); }` with `insert(pos, n, x)` forwarding to the out-of-line _M_fill_insert: the
//   default list (sentinel malloc'd and self-linked) lives in the `push ecx` frame word and is destroyed out of line on
//   both paths. The default list constructor initialises only the proxy's allocator base: STLport's `_M_node(__a, 0)`
//   leaves a `mov [esp+0Ch],0` before the malloc (the local's address escapes to the out-of-line callees, so VC7.1
//   keeps the store), which retail does not have.
// Model: the shared headers; explicit instantiation of the shared STLport vector; the list constructor without the null store (0x0067BFB0 opt-in).
// Pick-any: ?clear@?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEXXZ (home 0x004DA1A4) is emitted here but not referenced; the copy is the one the landed 0x00770990 emits (PK_DEBT).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "fable_string.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#include "stlport/fable_containers.h"

template void std::vector<std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::resize(unsigned int);
