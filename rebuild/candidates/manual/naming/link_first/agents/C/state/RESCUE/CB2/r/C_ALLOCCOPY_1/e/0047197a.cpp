// std::vector<pair<unsigned long, CAnimationEntry> >::_M_allocate_and_copy(unsigned int n, const pair<unsigned long, CAnimationEntry>* first, const pair<unsigned long, CAnimationEntry>* last) -- STLport: malloc n 20-byte animation-map entries (none for zero), copy-construct [first, last) into them, return the new block
// Leaf: _M_allocate_and_copy
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047197A, 84 bytes, `ret 0Ch` (thiscall: n, first, last; the empty allocator `this` is unused).
// Identity: the catalog's "AnimationVector_AllocCopy" is behavioural. The single caller is the vector operator= @ 0x00471865
//   (catalog "CAnimationSet::AssignAnimations") of CAnimationSet::Anims, a CVectorMap<unsigned long, CAnimationEntry>
//   (Ego_r.pdb): element pair<unsigned long, CAnimationEntry>, 4 + 16 bytes.
// Callees: malloc @ 0x00BFEA0E, CAnimationEntry::CAnimationEntry(const CAnimationEntry&) @ 0x00471954 (landed; out of line).
// Model: STLport 4.x _M_allocate_and_copy = allocate(n) + __uninitialized_copy(first, last, result, __false_type) with
//   _Construct inlined (`new (p) T(value)`: the null test, then pair's member-wise copy constructor -- the key dword, then
//   the CAnimationEntry copy constructor on +4). CAnimationEntry is local (no engine header; PDB 0x10 bytes: BankIndex,
//   AnimName, GroupName, CIVCountedPointer<CAnimComponentMap> Components).
// Shape: `pop ecx` after malloc = size TU (#pragma optimize("s", on)), no frame pointer; pair's copy constructor must be
//   `__forceinline` in this TU.
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- retail expands the pair's copy constructor here and calls CAnimationEntry's 0x00471954; without the flag
//   the compiler calls the pair's constructor.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
template std::pair<unsigned long, CAnimationEntry>* std::vector<std::pair<unsigned long, CAnimationEntry> >::_M_allocate_and_copy<const std::pair<unsigned long, CAnimationEntry>*>(unsigned int, const std::pair<unsigned long, CAnimationEntry>*, const std::pair<unsigned long, CAnimationEntry>*);
