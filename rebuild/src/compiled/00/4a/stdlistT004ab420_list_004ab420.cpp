// std::_List_base<CReactionMatch*, std::allocator<CReactionMatch*> >::~_List_base() -- STLport list base destructor: clear() (free
// every node, relink the sentinel to itself) then deallocate the sentinel.
// Leaf: ??1?$_List_base@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AB420, 62 bytes, thiscall, plain `ret`, /O2 (`lea esp,[esp]` loop-head pad; the sentinel
//   pointer is re-read from `this` after every free).
// Identity: the body is ~_List_base, not ~list: 0x004AC000 and 0x0067BC90 are 5-byte `jmp 0x004AB420` list::~list copies, as retail's
//   ~list<NUISystem::CComponent*> 0x0042B6D2 jumps to ~_List_base 0x0042ABCA (landed in this form). The element type is CReactionMatch*
//   by both direct callers: COpinionReactionManager::~COpinionReactionManager 0x004AC800 destroys member Reactions (+0x58, Ego_r.pdb
//   layout `list<CReactionMatch *>` Reactions) with `lea ecx,[esi+0x58] ; call 0x004AB420`, and CPersistContext::Transfer<list<CReactionMatch*> >
//   0x0067BFB0 (Ego_r.pdb + FableWin.pdb ?Transfer@..list@PAVCReactionMatch..) destroys its traits' DefaultVal list with it. The PDBs carry
//   Dinkumware lists (no _List_base type), so the template spelling is STLport's, as the landed 0x0042ABCA.
// PRIORITY def18 (DEF17): respelled from ??1?$list@UT_004ab420@@@std@@QAE@XZ (a row-local list over a placeholder element type) onto
//   stlport/fable_containers.h's default ~_List_base.
#include "stlport/fable_containers.h"
class CReactionMatch;
template std::_List_base<CReactionMatch*, std::allocator<CReactionMatch*> >::~_List_base();
