// std::iter_swap(SSwitchableLineList* a, SSwitchableLineList* b) -- swap two 16-byte (unsigned __int64 ID, list of lines) switchable line-list entries through a by-value temporary (key words + a fresh copy of the list), then destroy the temporary
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A82B10, 138 bytes, plain `ret` (/Gr: a in ecx, b in edx).
// Callees: malloc 0x00BFEA0E (the temporary's list sentinel), list<C2DLineF>::_M_insert_dispatch 0x005152C0 (landed),
//   list<C2DLineF>::operator= 0x00517720 (twice), the list destructor 0x005127A0 (the temporary).
// Identity: element = pair<unsigned __int64, list<C2DLineF> > (CNavigationLayer::SwitchableLineLists). Callers: the
//   __unguarded_partition at 0x00A83CFC (`iter_swap(first, last)`) and a tail jump at 0x00A834A0. Catalog
//   "GuiTree_SwapAndReorder" is propagated (wrong).
// Shape: STLport 4.6 -- `iter_swap(i1, i2)` -> inline `__iter_swap(a, b, value_type)`: `_Tp tmp = *a; *a = *b; *b = tmp;`
//   (pair copy ctor inline: key words into the frame, `_List_base(a)` sentinel, then the out-of-line range insert with
//   `pos` built in its slot; the pair's implicit assignment twice: key words + the list's operator=), then ~tmp.
//   __iter_swap must be __forceinline (plain `inline` stays an out-of-line cdecl call, 13 v 138), and the list's
//   operator=, destructor and range insert need same-TU noinline bodies: only then does VC7.1 treat tmp as
//   uncaptured -- the dead proxy zero store before the malloc disappears and the key's low word stays in ebp across
//   the calls (declaration-only: 144 v 138).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x005152C0 (landed): the real range insert as a same-TU noinline body.
//   0x005127A0: the list destructor (clear, then free the sentinel) as a same-TU noinline body.
//   0x00517720: list::operator= (STLport: assign the common prefix element-wise, then erase the surplus or insert the
//   rest) as a same-TU noinline body; the surplus erase 0x00512120 stays external.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a82b10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$swap@U?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@@std@@YIXAAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@0@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"

typedef std::pair<unsigned __int64,std::list<C2DLineF> > LineEntry;
typedef CKeyPairCompareLess<unsigned __int64,std::list<C2DLineF> > LineLess;
namespace std {
template void FABLE_FASTCALL swap(LineEntry&, LineEntry&);
}
