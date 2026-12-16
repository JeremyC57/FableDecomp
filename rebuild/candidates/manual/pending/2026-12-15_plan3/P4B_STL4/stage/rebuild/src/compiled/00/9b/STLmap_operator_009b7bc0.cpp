// std::map::operator[](const unsigned long& k) -- map<unsigned long,CDefPointer<CDefClassBase>>::operator[]: find the slot for key k, inserting a null def pointer when it is missing
// Flags: /Gr
// Leaf: ??A?$map@KV?$CDefPointer@VCDefClassBase@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@3@@std@@QAEAAV?$CDefPointer@VCDefClassBase@@@@ABK@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ??A?$map@KV?$CDefPointer@VCDefClassBase@@@@U?$less@K@std@@@std@@QAEAAV?$CDefPointer@VCDefClassBase@@@@ABK@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B7BC0, 115 bytes (+ int3 padding), thiscall `ret 4`.
// Grade: RELOCATION_MATCH -- chunk-422 recipe: insert_unique(hint, v) 0x009B6580 receives the pair temporary's address; a same-TU noinline stand-in that READS v but never keeps its address lets VC7.1 schedule the default value's stores as retail (the parked "pair zero-store scheduling" residue). A stand-in that ignores v lets VC drop the pair stores (101 bytes).
// Identity: CDefinitionManager::RecompiledDefs (Ego_r.pdb map<unsigned long, CDefPointer<CDefClassBase>> at +0xE0, retail
//   +0xC4); single caller CDefinitionManager::ClearDefsForRecompile 0x009AE6B0 (`RecompiledDefs[key] = def`).
//   Catalogued as `RBTree_FindOrInsert_Uint`.
// Callees: _Rb_tree::insert_unique(iterator, const value_type&) @ 0x009B6580 (iterator returned through a hidden pointer --
//   the key's dead argument slot).
// Layout: STLport tree node {color, parent +4, left +8, right +0xC, value +0x10: key +0x10, mapped +0x14}; the map is the
//   12-byte _Rb_tree {_M_header +0, _M_node_count +4, empty less<> +8}.
// Shape: STLport `i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i = insert(i, value_type(k, _Tp()));
//   return (*i).second;` with _M_lower_bound inlined (key hoisted into ebx, unsigned `jb`).
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CDefClassBase {                                  // counted def object: vptr, reference count +4
public:
    virtual ~CDefClassBase();
    long RefCount;                                      // +0x04
};
enum ENullDef { NULL_DEF };

template <class T> class CDefPointer {                  // 4 bytes: the counted def object
public:
    CDefPointer(ENullDef = NULL_DEF) : Object(0) {}
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) ++Object->RefCount; }
    T* Object;
};

namespace std {
template CDefPointer<CDefClassBase>& map<unsigned long, CDefPointer<CDefClassBase> >::operator[](const unsigned long&);
}
