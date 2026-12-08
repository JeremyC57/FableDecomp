// std::_Rb_tree<unsigned long, pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>, ...>::operator=(const _Rb_tree&) -- the PairContractions tree's assignment: clear, then deep-copy the source tree under the header
// Leaf: ??4?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD6140.
// NFB11 run tree6140 (D-NFB10-2): this body is the TREE assignment, not map::operator=. Proof both ways:
//   - 0x00AD64A0 (18 bytes: mov eax,[esp+4]; push esi; push eax; mov esi,ecx; call 0x00AD6140; mov eax,esi; pop esi; ret 4) is STLport
//     4.6 map::operator= `_M_t = x._M_t; return *this;` forwarding to this body; FableWin.pdb map<ul,CCR>::operator= (0002:30660528) is a
//     28-byte forwarder too, and FableWin's _Tree<_Tmap_traits<ul,CCR>>::operator= (0002:30694960, 230 bytes, EH) is the body.
//   - Retail callers of 0x00AD6140: 0x00AD64A0 (map op=), 0x00AD7050 (COptimisedVertex::operator=, map op= inlined) and 0x00ACA59B
//     (UpdatePairContractions, binds this tree spelling); Ego_r.pdb has neither operator= of this map (no public, no proc).
// Body: stlport/fable_map.h FABLE_RETAIL_STLP_TREE_ASSIGN_BODY (STLport 4.6.2 _tree.c operator=), explicit instantiation; _M_erase 0x00AD5240
//   pk_all EQ, _M_copy 0x00AD43A0 called out of line. Replaces the local std / _Rb_tree / map model (FABLE_FORCEINLINE tree op= in a
//   local map::operator=) that gave this address the map spelling.
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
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
typedef pair<const unsigned long, QuadricOptimiserInternals::CContractionReference> _PairContractionValue;
typedef _Rb_tree<unsigned long, _PairContractionValue, _Select1st<_PairContractionValue>, less<unsigned long>, allocator<_PairContractionValue> > _PairContractionTree;
template _PairContractionTree& _PairContractionTree::operator=(const _PairContractionTree&);
}
