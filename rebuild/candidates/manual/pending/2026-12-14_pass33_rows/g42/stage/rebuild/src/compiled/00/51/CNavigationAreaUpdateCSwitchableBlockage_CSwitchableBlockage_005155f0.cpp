// CNavigationAreaUpdate::CSwitchableBlockage::CSwitchableBlockage() -- default constructor: UniqueID left unset, the STLport LineList built with its self-linked sentinel node
// Leaf: ??0CSwitchableBlockage@CNavigationAreaUpdate@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005155F0, 32 bytes, `ret` (thiscall, returns this). No direct caller in the image.
// Identity: a constructor (`mov eax,esi` return) that leaves +0..+7 untouched and builds an STLport list at +8 whose
//   node is 0x18 bytes (8-byte link + a 16-byte element). Ego_r.pdb CNavigationAreaUpdate::CSwitchableBlockage is
//   {unsigned __int64 UniqueID +0; list<C2DLineF> LineList +8} with C2DLineF 16 bytes (two C2DVectors) -- the list of
//   16-byte line records handled by the neighbouring STLport list bodies 0x005152C0 / 0x00515420. The catalog's
//   "StdList_ConstructMember" is descriptive. (A pair<unsigned __int64, list<..> > default constructor would zero
//   `first`, so the owner is the blockage record with an implicit/empty constructor.)
// Retail layout: the STLport list is the bare 4-byte sentinel pointer (`_STLP_alloc_proxy<_Node*>`), so the retail
//   record is 0x10 bytes (PDB 0x18 with the Dinkumware 12-byte list).
// Callee: malloc @ 0x00BFEA0E (`__cdecl`, result kept: `add esp,4`).
// Shape: STLport `_List_base(const allocator_type&) : _M_node(a, 0) { _Node* n = _M_node.allocate(1); n->_M_next = n;
//   n->_M_prev = n; _M_node._M_data = n; }` -- the null initialiser stored before the call, allocate(1) folded to a bare
//   malloc(0x18).
// Coordinator fix (pass 33 rows kit g42, route R-LNK2005-HEADER, 2026-12-14): Codex pass 33 row 0x00509A20
//   CWorldMap::GetMapNavigationAreaUpdateInfo builds blockage records from engine/CNavigationAreaUpdate.h, whose in-class constructor
//   `CSwitchableBlockage() {}` it emits as a pick-any COMDAT; this row defined the constructor strongly over row-local models of
//   C2DVector / C2DLineF / allocator / _STLP_alloc_proxy / the list (the retail record: UniqueID +0, list<C2DLineF> LineList +8), so the
//   real VC7.1 link of the two gave LNK2005. The row now takes the shared header (the same record, the repo's STLport list) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper that constructs the record in place (a constructor's address cannot be
//   taken; GOTCHAS nf86 / nf88; EXTRA_RULES 2026-12-08 B12A 1: it names only the leaf). Measured: the same section bytes as HEAD's strong
//   copy (c32x/work/comdat.py). The Leaf line is now the full symbol. Was: the local models and the strong constructor (about 60 lines).
#include <new>
#include "engine/CNavigationAreaUpdate.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared in-class constructor out of line as a pick-any COMDAT (retail
// 0x005155F0 is that out-of-line copy). Internal to this TU; never called.
void ReferenceOwner(void* storage) { new (storage) CNavigationAreaUpdate::CSwitchableBlockage(); }
}
