// std::set<long>::~set() -- STLport 4.6 container destructor (implicit): the member _Rb_tree's destructor inlined -- clear() (the out-of-line _M_erase), then free the header node
// Leaf: ??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AC8A0, oracle length 66 bytes, thiscall plain `ret`, /O2. No caller (no E8/E9 site, no data
//   reference): an uncalled COMDAT, kept because retail links without /OPT:REF.
// Identity (setdtor, NFB17 2026-12-09; F-NFB16-1): the implicit ~set<long> of the world TU.
//   (1) Name: FableWin.pdb ??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ (debug\definition_manager.obj, 0x0191F03E); the spelling is
//       also what VC7.1 emits for std::set<long>::~set on stlport/fable_map.h.
//   (2) Compiland: Ego_r.pdb's module stream release\world.obj emits std::set<long>::~set (with ~_Tree<set<long> > beside it, both folded
//       there to 0x004B36E0). The same module holds COpinionReactionManager::~COpinionReactionManager, which is retail 0x004AC800, with its
//       ??_G at 0x004ACA70; both are this function's neighbours.
//   (3) Shape: every retail tree with trivially destroyed values keeps a ~_Rb_tree + ~set / ~map pair of this 66-byte body in its TU (scan
//       of .text: e.g. 0x00696D10 / 0x00696E20, 0x006F24D0). Here the set<long> pair is ~_Rb_tree 0x004AC140 (landed) and this ~set.
//   The other unreferenced copy, 0x00519F50 (world_map TU), is not this name: one name per address; it stays held (NFB17 HELD.tsv).
//   Was the made-up ??1CRetailTree_erase004a9cb0@@QAE@XZ (shared with 0x00519F50).
// Callees: std::_Rb_tree<long,...>::_M_erase 0x004A9CB0, free 0x00BFEA14.
// Model: the shared stlport/fable_map.h set. The helper below is not a retail function; it makes VC7.1 emit the implicit destructor as its
//   own COMDAT, as in the landed 0x00696E20 / 0x009C2C10 rows. The qualified call keeps VC7.1 from also emitting an
//   (unbound) ??_G?$set pick-any copy, which the unqualified `container->~set()` adds.
#include "stlport/fable_map.h"

void DestroySetOfLong(std::set<long>* container) { container->std::set<long>::~set(); }
