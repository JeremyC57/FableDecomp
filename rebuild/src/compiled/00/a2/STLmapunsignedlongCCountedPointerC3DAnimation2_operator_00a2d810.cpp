// std::map<unsigned long, CCountedPointer<C3DAnimation2> >::operator[](const unsigned long& k) -- the animation instance slot for a key: lower_bound it, insert an empty counted pointer when absent, return the mapped pointer
// Grade: RELOCATION_MATCH (agent902, 4th grade) -- chunk-422 same-TU noinline insert_unique stand-in that reads v AND may write its counted pointer: a read-only stand-in lets VC7.1 fold the pair's release away (123), none keeps the escaped-pair scheduling (155).
// Leaf: ??A?$map@KV?$CCountedPointer@VC3DAnimation2@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@3@@std@@QAEAAV?$CCountedPointer@VC3DAnimation2@@@@ABK@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members unchanged are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2D810, 150 bytes (+ int3 padding), thiscall `ret 4`.
// Identity: C3DAnimationInfo::CAnimationData::Animations (Ego_r.pdb `map<unsigned long, CCountedPointer<C3DAnimation2> >`
//   at +0x1c of the 64-byte CAnimationData); the only caller is C3DAnimationInfo::BuildAnimationInstance (0x00A26BDE:
//   `lea ecx,[esi+1Ch]`). The catalog's "rbtree_lookup_or_insert" is descriptive.
// Callees: STLport `_Rb_tree::insert_unique(iterator, const value_type&)` @ 0x00A2CCF0 (iterator by value, result through a
//   hidden pointer), the count block's DeleteFunc (`mov ecx,[blk+8] ; call [blk+4]`), operator delete @ 0x00BFE9BC.
// Layout: node: color +0, parent +4, left +8, right +0xc, key +0x10, CCountedPointer {Data, Info} +0x14.
// Shape: STLport `iterator i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i = insert(i, value_type(k,
//   _Tp())); return (*i).second;` -- `_M_lower_bound` inlined (unsigned key, `jb` to the right child; `this` stays in ecx
//   for the call), the pair temporary in a 12-byte frame (key stored before the pushes, the empty pointer's two zero
//   stores after them), the iterator copy built in its argument slot, the insert result homed in the dead key slot; the
//   pair's counted pointer is released through a local block pointer (`dec [esi] ; jne`), its zero stores dead.
// Tried (chunk agent): nested / member-form / && releases through a local block pointer, a static Release helper
//   (155-161v150); the residue was the opaque insert_unique, which made the pair temporary escape.
void __cdecl operator delete(void* p);                  // 0x00BFE9BC

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DAnimation2;

template CCountedPointer<C3DAnimation2>& std::map<unsigned long, CCountedPointer<C3DAnimation2> >::operator[](const unsigned long& k);
