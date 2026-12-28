// std::vector<std::pair<unsigned __int64, std::list<C2DLineF>>>::operator=(const vector& x) -- STLport vector assignment of the switchable line-list entries (64-bit key, line list): reallocate and copy-construct when x outgrows the capacity, else assign over the live entries and destroy the surplus, or assign the overlap and copy-construct the rest
// Leaf: ??4?$vector@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@V?$allocator@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A84940, 285 bytes, thiscall `ret 4`, returns *this.
// Identity (proven): the landed CNavQuadTree::CNavigationLayer::operator= 0x00A85700 assigns SwitchableLineLists' data
//   vector (CVectorMap<unsigned __int64, list<C2DLineF>, ...>, Ego_r.pdb) through this row and binds exactly this symbol;
//   its callees are the landed pair<unsigned __int64, list<C2DLineF> > helpers __uninitialized_copy 0x00A83340,
//   __destroy_aux 0x00A83420 and __copy 0x00A82000.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the inline _M_allocate_and_copy / _M_clear), the three helpers above
//   (__fastcall first/last + the stack arguments; __copy_ptrs is inline, reaching __copy with the random-access tag and
//   the null distance pointer).
// Shape: STLport 4.6 vector.c `operator=` verbatim; the tag-taking helpers are the bodies of the shared header, in sight and out of line; they never
//   read their tags, so the tags are homed on x's argument slot as in retail.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::pair<unsigned __int64, std::list<C2DLineF> > SwitchableLines;
template std::vector<SwitchableLines>& std::vector<SwitchableLines>::operator=(const std::vector<SwitchableLines>&);
