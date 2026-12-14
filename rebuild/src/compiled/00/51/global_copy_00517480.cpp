// __copy(C2DLineF* first, C2DLineF* last, back_insert_iterator<list<C2DLineF> > result, const random_access_iterator_tag&, int*) -- STLport random-access copy into a back inserter: push every navigation line of [first, last) onto the end of the list
//
// Retail 0x00517480, 122 bytes (+ int3 padding to 128), `ret 10h`: /Gr __fastcall with the hidden back_insert_iterator result in ecx, first in
//   edx; last, the iterator (the list pointer), the category tag and the _Distance* tag on the stack.
// Callee: 0x00BFEA0E malloc (0x18-byte list nodes: links + a 16-byte C2DLineF).
// Callers: copy() 0x00518FB0 (`push 0` = the _Distance* tag), and the navigation setup 0x00509A20 / 0x005198B0 bodies.
// Shape: STLport `for (_Distance n = last - first; n > 0; --n) { *result = *first; ++first; ++result; } return result;`
//   with back_insert_iterator::operator= -> list::push_back -> insert(end(), x) inline: _M_create_node (malloc +
//   placement copy of the four dwords, null test on node+8) and the link with both neighbours cached (as 0x00517130).
//   `last - first` is the `sar 4` byte difference counted down in ebp; the hidden result pointer is spilled to the
//   `push ecx` slot.  The retail TU is /Gr (explicit __fastcall here).
// Lever: C2DVector keeps its user-written memberwise copy constructor (FableWin.pdb ??0C2DVector@@QAE@ABV0@@Z); with the
//   implicit one VC copies the line through a second pointer register, takes ebp for the result pointer and spills
//   the count to the `last` slot (138 v 122 bytes).
// Label: catalog "LinkedList_InsertRangeFromArray" (propagated).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00517480 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ??$__copy@PAVC2DLineF@@V?$back_insert_iterator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAVC2DLineF@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> Lines;
typedef std::back_insert_iterator<Lines> Inserter;
namespace std {template Inserter __fastcall __copy(C2DLineF*,C2DLineF*,Inserter,const random_access_iterator_tag&,int*);}
