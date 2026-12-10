# ESCALATE 0x00BDC510 CEngineLandscapeMap::UpdateForeground (FIX6, 2026-12-10; continues FIX5's escalation)

Status: near match, one operand pair. Graded against the true 1134-byte extent (q.py QLEN=1134; the catalog oracle 1131 is its prefix).
Source: `00bdc510_nearmatch.cpp` = FIX5's near match with the for-scope idiom `if (0) ; else for` on all six loops (FableWin.pdb 0x02CC7860 has
the `xor r,r ; je ; jmp` prefix in front of each: 0x02CC7E5A, 0x02CC7E87, 0x02CC7F47, 0x02CC7F74, 0x02CC8064, 0x02CC808D).

## The defect (unchanged)
0x00BDC6F7 new[] count: retail `mov edi,[esi+0x10] ; imul edi,[esi+0xc]` (PatchGridHeight loaded first), ours `mov edi,[esi+0xc] ; imul
edi,[esi+0x10]`. Same length; every other instruction equal after relocation masking (tools/sd.sh on the side-by-side).

## FIX6 variants (8 grades), all on top of FIX5's 12
| variant | result |
|---|---|
| for-scope idiom on all six loops (FableWin prefixes) | same single diff |
| `long no_patches = W*H` at the top of the `!Patches && MapFileEntry.get()` block, used by new[] only | computed at the block top, still W-first; 3 hunks |
| same, also used by the range check | DIFFER(1118v1134) |
| same, also used by the read size | DIFFER(1118v1134) |
| local just before new[], used by new[] and the range check | same single diff |
| `[(unsigned long)W * H]`, `[W * (unsigned long)H]` | same single diff |
FIX5 already tried H*W / W*H order, local types, unsigned casts, size rewrites, nested ifs, an else-if chain, a reference loop.

## Reading
c2 orders the two loads independently of the source order of the product (W*H and H*W give the same bytes). The read-size site (0x00BDC695,
`W*H*GetFileHeaderSize()`) comes out H-first in both builds, and the range check (`mov ecx,[H] ; mov eax,[W] ; imul eax,ecx`) matches. What
makes retail's new[] product H-first lies outside the expression and was not found. FableWin evaluates every product W-first (source order).
Not attempted: locating c2's commutative-operand choice in c2.dll with a tracer (the binl hooks FAB1 found cover the inline heuristic only).

## Table work if it ever lands
As FIX5's ESCALATE_00bdc510/ESCALATE.md lists (CEngineLandscapePatch ??_U / Initialise / ctor / LoadHeader / UpdateForeground bindings, the
`?DAT_01436ea8@@3PAEA 01436ea8` delete with witness 00bdc510, the catalog length 1131 -> 1134).

## Context bisection (5 diagnostic compiles, not match attempts; total FIX6 grades on this row: 13)
Each removes one other use of the two members and reads the new[] site's load order in the build: read-size product -> constant; range-check
product -> PatchGridWidth alone; header-loop `y` bound -> 4; header-loop `x` bound and index stride -> 4; the whole out-of-range branch
(ClearLoadingPatches, dynamic update loops, delete[]) removed. The new[] product stays `mov edi,[W] ; imul edi,[H]` in all five, so no other
occurrence in this function drives the order: the choice is local to the new[] expansion (or to something not expressible in the source).
Verdict: unmatched within budget. This is not proven unmatchable. FIX5 and FIX6 spent about 43 grades between them; FIX6 used 13 of its 50.

Untried lead: GOTCHAS line 466 (Account B, 2026-11-20, measured in c2.dll 13.10.3077).
- c2 sorts the operands of a commutative mul by `depth<<24 | size<<16 | hash16`, with hash16 = symbol number << 5.
- Symbol numbers come 32 at a time, so the order flips where two symbols straddle a 32-block.
- The lever is the count of symbols allocated before the imul (helper shapes, inlined locals and returns), not the spelling of the product.
  That would explain why no product spelling and none of the five context removals moved it.
- A kit and a worked example are in rebuild/candidates/manual/pending/2026-11-20_c2_symbol_order/.
- Recommendation: a c2 symbol-order pass with that kit before UNMATCHED_ROWS.
