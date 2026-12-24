// std::vector<std::pair<unsigned long, CSoundPair> >::_M_allocate_and_copy(unsigned int n, const pair* first, const pair* last) -- STLport: malloc n 12-byte (key, sound pair) entries (none for zero), placement-copy [first, last) into them, return the new block
// Leaf: _M_allocate_and_copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045D125, length 80 bytes, `ret 0Ch` (thiscall: n, first, last).
// Callees: malloc @ 0x00BFEA0E.
// Label: the catalog "CActiveFile_AssignVector12" is behavioural. The single caller is the vector's operator= @ 0x0045CFDE,
// called from CSoundMap::operator= @ 0x0045CFAD for SoundMap, a CVectorMap<unsigned long, CSoundPair> (the PDB CVectorMap
// is a vector of pair<key, value> plus Compare/Dirty bytes: retail copies the byte at +0x0D right after); PDB CSoundPair
// is 8 bytes (FirstSound, LastSound).
// Model: STLport 4.x _M_allocate_and_copy = allocate(n) + __uninitialized_copy(first, last, result, __false_type) with
// _Construct inlined (`new (p) T(value)`: the null test); STLport's pair has an explicit memberwise copy ctor, so the
// element copies as three dword moves through one register instead of a `rep movsd` block.
// Shape: `pop ecx` after malloc = size TU (#pragma optimize("s", on)), no frame pointer.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_containers.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
template std::pair<unsigned long, CSoundPair>* std::vector<std::pair<unsigned long, CSoundPair> >::_M_allocate_and_copy<const std::pair<unsigned long, CSoundPair>*>(unsigned int, const std::pair<unsigned long, CSoundPair>*, const std::pair<unsigned long, CSoundPair>*);
