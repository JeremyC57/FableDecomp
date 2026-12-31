// Leaf: ?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXIABVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@Z
// std::vector::resize(size_type new_size, const value_type& x) -- (vector<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo >) STLport resize: shrink by erasing [begin() + new_size, end()) (copy down, destroy the stale tail), or grow by inserting new_size - size() copies of x at the end
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052C630, 105 bytes (+ int3 padding), thiscall, `ret 8`.
// Identity (proven): std::vector<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo >::resize(unsigned int, const NThingManager::CEntityRuntimePersistence::CEntityScriptInfo&); evidence: its only caller is resize(n) 0x0052C6A0 (binding ?resize@CEntityScriptArray@CEntityRuntimePersistence@NThingManager@@QAEXI@Z -- an invented container name for CArray<CEntityScriptInfo>), run by CEntityRuntimePersistence::SetGamePersistentSaveData 0x00523860 and its neighbours on LevelPersistentEntityScripts / GamePersistentEntityScripts (Ego_r.pdb CArray<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo>); the destroy callee 0x0052BD70 is bound over CEntityScriptInfo, the retail element is 24 bytes (Script, SaveData CArray<unsigned char>, UncompressedSize, Valid), and FableWin.pdb holds ?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@...@std@@QAEXI@Z.
// Label: the manifest's "resize" is right in kind but propagated from a byte-identical body elsewhere (family J087: the
//   105-byte resize(n, x) of 20/24/40-byte class elements; retail has no identical-code folding, so each address is its own element type).
// Callees: __copy<T*, T*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x0052BD10 (erase's __copy_ptrs,
//   __fastcall, `ret 0Ch`); __destroy_aux<T*>(first, last, const __false_type&) 0x0052BD70 (erase's _Destroy, __fastcall,
//   `ret 4`); _M_fill_insert(pos, n, x) 0x0052C300 (insert(end(), n, x), thiscall, `ret 0Ch`).
// Shape: STLport 4.6 _vector.h `resize(n, x)` with erase(first, last) inline; the tag temporaries live in the dead new_size slot.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template void std::vector<TElement>::resize(unsigned int, const TElement&);
