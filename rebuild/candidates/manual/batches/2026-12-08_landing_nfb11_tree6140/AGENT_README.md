# tree6140 (NFB11) -- 0x00AD6140 is the map<ul,CCR> TREE operator=; 0x00AD7050 COptimisedVertex::operator= onto the shared headers

Rows: 0x00AD6140, 0x00AD7050 (A rows; neither is in UNMATCHED_ROWS). orig/ equals HEAD (lcrest stale stage).

## Identity, proved both ways
- Forward: 0x00AD64A0 (18 bytes: `mov eax,[esp+4]; push esi; push eax; mov esi,ecx; call 0x00AD6140; mov eax,esi; pop esi; ret 4`) is
  STLport 4.6 `map::operator=` (`_M_t = x._M_t; return *this;`). It forwards to 0x00AD6140, so 0x00AD6140 is the tree's operator=.
- Reverse: 0x00AD6140's body is _tree.c operator=: a this==&x test, clear through _M_erase 0x00AD5240, a header reset, _M_copy 0x00AD43A0,
  and the leftmost / rightmost walks. Retail callers are 0x00AD64A0 (map op=), 0x00AD7050 (COptimisedVertex op=, map op= inlined) and
  0x00ACA59B (UpdatePairContractions, which already binds the tree spelling).
- PDBs: FableWin.pdb has `std::map<ul,CCR>::operator=` (0002:30660528, code size 28, a forwarder) and
  `std::_Tree<_Tmap_traits<ul,CCR>>::operator=` (0002:30694960, code size 230, EH: the body). Ego_r.pdb has neither (no public, no
  proc), and Ego_d carved names have no ??4 for this map. The tree spelling takes the repo's STLport form (EXTRA_RULES 2026-11-20).

| address | old self | new self |
|---|---|---|
| 0x00AD6140 | ??4?$map@KVCContractionReference@...V?$allocator@...@4@@std@@QAEAAV01@ABV01@@Z | ??4?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@...@std@@QAEAAV01@ABV01@@Z |
| 0x00AD7050 | ??4COptimisedVertex@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z | unchanged |

leaf_given (SELF_SYMBOLS.tsv): 00ad6140 -> the full tree spelling (it had no self_symbols line in $W). 00ad7050: `??4COptimisedVertex` -> the
full self.

## Ports
- 0x00AD6140: stlport/fable_map.h FABLE_RETAIL_STLP_TREE_ASSIGN_BODY (NF64), as an explicit instantiation. It replaces the local std model
  whose FABLE_FORCEINLINE tree op= sat inside a local map::operator=. pk_all: _M_erase 0x00AD5240 EQ.
- 0x00AD7050: engine/QuadricOptimiserTypes.h (COPTIMISEDVERTEX_GROUPS + PERFORMSUBCONTRACTION) + fable_map.h, with no tree-assign body
  visible. STLport set / map assignments are implicit, so the three calls are the trees' operator= by their selves: 0x00AD3720
  (`??4?$_Rb_tree@KKU?$_Identity@K@std@@...`), 0x00AD3E30 (map<ul,float> tree) and 0x00AD6140. An emission helper (one assignment)
  makes VC emit the implicit op=. Before: HEAD strict LEAF_MISMATCH. Now: strict and non-strict RELOCATION_MATCH PASS.
No header file changed (no HEADERS/); existing macros only.

## Table lines (TABLE_CHANGES.tsv, witness 00ad7050): three deletes
- `??4?$map@KVCContractionReference@...U?$allocator@...QAEAAU01@ABU01@@Z 00ad6140` (the D-NFB10-3 local spelling)
- `??4?$map@KMU?$less@K@std@@U?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEAAU01@ABU01@@Z 00ad3e30`
- `??4?$set@KU?$less@K@std@@U?$allocator@K@2@@std@@QAEAAU01@ABU01@@Z 00ad3720`
After this run, 0x00AD6140 has one spelling: its self, which equals the 0x00ACA450 binding. 0x00AD3720 still has
`??4STree_00ad3720@@... (00ad6360)` and the 3-arg `??4?$_Rb_tree@KKU?$less@K@std@@@std@@... (00ad6b50)`. Those binders are not in
this run (FLAGS F-NFB11-5).
relabel.tsv: 0x00AD6140's module std::map<...> -> std::_Rb_tree<...> (name operator=).
T3_PULL.tsv: nf313 0x00AD6140, released (REL=nf313). That line's cause is 0x00AD7050's local map model and the made-up X_00aca450 scope
(respelt by NFB10 quad).

## F-NFB10-6 (self_symbols leaf_given of 0x00AD1FC0 / 0x00AC6E80): already applied in the main checkout and in $W
- 00ad1fc0: before `??4CContractionReference` -> after `??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z`
- 00ac6e80: before `??YCQuadric` -> after `??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z`
Exact lines now in self_symbols.tsv (address, symbol, status, leaf_given):
`00ad1fc0	??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z	RELOCATION_MATCH	??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z`
`00ac6e80	??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z	MATCH	??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z`
No further change needed.

## Gates
RELOCATION_MATCH PASS x2, strict and non-strict (runwork + after sandbox). relsym 0 problems. pk_all no NEQ. ppcheck same; vtgate2 / vtmi OK;
purity genuine x2. Tests: the HEAD behaviour tests, PASS. land_check pre stops only at the claim; lcrest (REL=nf313) PASS. Tracker:
00ad3e30 split_unknown -> agree_std; 00ad6140 split_fixable -> agree_std.
