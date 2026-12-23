// CArray<CDefPointer<const CCreatureGenerationFamilyDef> >::push_back(const CDefPointer<const CCreatureGenerationFamilyDef>& x) -- append a counted family-def pointer (copy-construct in place, adding a reference to a non-null def), or grow through _M_insert_overflow when full
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CA350, 57 bytes, thiscall `ret 4`.
// Identity: the only caller is CTCCreatureGeneratorCreator::FrameUpdate (0x007C99F0, call at 0x007C9BD5), which fills
//   a CDefPointer local through CDefinitionManager::GetDef<CCreatureGenerationFamilyDef> (0x0074D220), tests the def's
//   +0x48 (DifficultyLevel: PDB +0x50, after a 0x3c retail def base and a 12-byte STLport Creatures vector) against
//   the hero level and pushes the pointer. Ego_r.pdb and FableWin.pdb both define
//   ?push_back@?$CArray@V?$CDefPointer@$$CBVCCreatureGenerationFamilyDef@@@@@@QAEXABV...@Z out of line (and no
//   vector<CDefPointer<const CCreatureGenerationFamilyDef> >::push_back), so this is the CArray member with the STLport
//   body inlined into it (GOTCHAS: CArray::push_back carries the body, the 0x006BF410 recipe). Was landed as
//   "std::vector<CDefPointer<const CDefClassBase> >::push_back" (a stand-in pointee); the catalog label
//   "vector_PushBack_CCountedPtr" is descriptive.
// Callees: vector<...>::_M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool) @ 0x007CA250.
// Layout: CDefPointer<T> holds a CDefPointeeBase* (Ego_r.pdb), reference count at +4; retail CArray is the bare
//   12-byte STLport vector.
// Shape: STLport push_back: `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, __false_type(), 1, true);` -- the placement-new null test, the copy constructor's
//   add-ref after the pointer store, `add [ecx+4],4`. The empty tag is homed on x's argument slot (`lea edx,[esp+0Ch]`
//   pushed before x): VC7.1 does that only when _M_insert_overflow has a same-TU noinline body that reads x and leaves
//   the tag unnamed (the 0x007B4F20 recipe).
// Leaf: ?push_back@?$CArray@V?$CDefPointer@$$CBVCCreatureGenerationFamilyDef@@@@@@QAEXABV?$CDefPointer@$$CBVCCreatureGenerationFamilyDef@@@@@Z
// Model (2026-12-23): the local stand-ins replaced by stlport/fable_containers.h, engine/CDefPointer.h and engine/CArray.h.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CArray.h"
class CCreatureGenerationFamilyDef;
template void CArray<CDefPointer<const CCreatureGenerationFamilyDef> >::push_back(const CDefPointer<const CCreatureGenerationFamilyDef>&);
