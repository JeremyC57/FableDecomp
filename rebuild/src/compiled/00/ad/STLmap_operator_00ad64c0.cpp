// std::map<unsigned long, QuadricOptimiserInternals::CContractionReference>::operator[](const unsigned long& k) -- find a vertex's pair contraction by partner index, inserting a default reference when absent (COptimisedVertex::PairContractions)
// Leaf: ??A?$map@KVCContractionReference@QuadricOptimiserInternals@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@4@@std@@QAEAAVCContractionReference@QuadricOptimiserInternals@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD64C0, 0x9E bytes (+ int3 padding), thiscall, `ret 4`, returns &(*i).second.
// Name: STLport 4.6 map<unsigned long, CContractionReference>::operator[] (repo STLport spelling, EXTRA_RULES 2026-11-20; Ego_r.pdb
//   0x00C6BBD0 + FableWin.pdb 0x034CC7E0 carry this ??A spelling; Ego_r.pdb COptimisedVertex::PairContractions is this map). Was the
//   local three-argument model ??A?$map@KVCContractionReference@QuadricOptimiserInternals@@U?$less@K@std@@@std@@...; the landed binder
//   0x00ACA830 and B's 0x00ACCBF0 already bind this spelling (NFB10 run quad, acctB_b12ab8).
// Callees: _Rb_tree::insert_unique(iterator, const value_type&) 0x00AD52A0, the count block's DeleteFunc (+4, data in ecx), operator
//   delete 0x00BFE9BC (the temporary value's ~CCountedPointer).
// Model: stlport/fable_map.h map::operator[] with B's same-TU opt-ins FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY +
//   FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY (B12A: the map operator[] copy in 0x00ACCBF0's object equals this address), over the
//   shared Quadric CContractionReference; explicit instantiation of the member. The TU's out-of-line iterator ++ / -- call
//   _Rb_global<bool>::_M_increment / _M_decrement, so it takes the size-optimised owner bodies (0x004292C0 / 0x004294E2) through
//   FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 + FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (pk_all: every copy EQ).
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace std {
template QuadricOptimiserInternals::CContractionReference&
map<unsigned long, QuadricOptimiserInternals::CContractionReference>::operator[](const unsigned long&);
}
