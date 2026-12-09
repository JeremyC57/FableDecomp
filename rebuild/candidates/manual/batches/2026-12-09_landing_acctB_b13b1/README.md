# B13B run 1 landing, 2026-12-09 (Account B): four rows

Agent B13B (brief `pending/2026-12-09_b_authoring/BRIEF.md`), pool B orders 1, 3, 5 and 6.
- Order 4, 0x00507070, is held for object mode: compile_order (UNMATCHED status, `$S/w22/b1208/00507070/BLOCKED.md`).
- Order 2, 0x00671600, carries into run 2.

| row | grade | flags | what made it match |
| --- | --- | --- | --- |
| 0x00A2F740 C3DMeshStats::InitialiseFromFileData | RELOCATION_MATCH PASS | `/Gr` | A's C2B source (`pending/2026-12-08_c2barrier`), finished for landing (below) |
| 0x00A3C3B0 C3DAnimationBlendState::SetInterpolate | RELOCATION_MATCH PASS | - | one-expression GFGetInterpolatedValue body plus parentheses at the call site (below) |
| 0x00920200 GetAllThingsInRoughArea<const CThingObject, vector<const CThingObject*>, Bind2<CanBeUsedAsCover, CIsNotInList>> | RELOCATION_MATCH PASS | `/d2inlT68` | explicit instantiation of the shared CThingSearchTools.h template on the caller TU's set |
| 0x007C5110 GetAllThingsInRoughArea<CThingCreatureBase, list<CIntelligentPointer<CThingCreatureBase>>, Bind2<IsNot, In2DRange>> | RELOCATION_MATCH PASS | `/Gr` | explicit instantiation on the landed 0x0091A750 define set plus FABLE_RETAIL_CINTELLIGENTPOINTER_COPY |

**0x00A2F740.** C2B reached RELOCATION_MATCH. B13B finished the landing work:
- AllocateBuffers is declaration-only. The strong same-TU copies GetRoot 0x00A32620 and PackNames 0x00A2EEF0 each grade EQ at their own
  address (the row's Debt line, R3 step 3).
- The pick-any copies are fixed with existing opt-ins: insert_unique by CCHARSTRING_LESS_INLINE / CBASICSTRING_LESS_BODY / CRC32TAB_PASS29;
  less and _M_decrement by CCHARSTRING_FORCEINLINE_LESS / STLP_LESS_CCHARSTRING_SIZE_BODY / STLP_RB_GLOBAL_DECREMENT_SIZE_BODY.
- The stale `// Inline-budget:` line is gone.
- `#pragma intrinsic(memcpy)` is in the source, as in 311 landed rows.

**0x00A3C3B0.** The residue was c2's region cut (every 81 IL tuples) in copy 3 of the 4x-unrolled loop.
- The opt-in FABLE_RETAIL_GFGETINTERPOLATEDVALUE_NAMED (a named helper body) puts a no-code tuple between the fmul and the fadd; retail's
  sits after the fadd. The one-expression body, without that opt-in, fixes it.
- FableWin 0x01D8E920 is `fsub; fmul; fadd; fstp/fld`; the fstp/fld pair is the debug build's float-return spill (GFSqr shows the same).
- The parentheses round both lerp results at the call site are written as in retail's expression grouping.
- Open note for later: the NAMED opt-in's header comment matches FableWin on instruction count only, not order; rows that use it may want
  a look. No header changed.

**0x00920200 / 0x007C5110 (template family).**
- 0x00920200: CIsNotInList is in an anonymous namespace, so this instance lives in the caller TU (landed 0x0091F140); the row repeats that
  TU's defines and its internal-linkage CIsNotInList::operator(). `/d2inlT68` is the flag that caller records for the TU (stock flags give
  DIFFER(774v640)); it was taken from that row, not swept.
- 0x007C5110: `/Gr` is the caller TU's flag; the source matches with and without it.
- The pool's module / name column was a propagated label; the bound leaf and the body give the names above.

**Checks.**
- Strict vland at landing: all four RELOCATION_MATCH PASS, no WARN. No header changes, so no includer recheck.
- Pick-any (pk_all on the lander's objects):
  - 0x00A2F740: 47 EQ, 11 EQ_AMBIG, 1 NEQ.
  - 0x00A3C3B0: 4 EQ, 34 EQ_AMBIG.
  - 0x00920200: 3 EQ.
  - 0x007C5110: 5 EQ, 1 NEQ.
- Both NEQ copies are not leaf-bound, are not reached, and are already bound at HEAD. Under EXTRA_RULES (pick-any section) that makes them
  debt, booked in T3_PORT_QUEUE as `acctB_b13b1`:
  - ??MCCharString 0x009E6530, emitted by 0x00A2F740;
  - list<CIntelligentPointer<CThingCreatureBase>>::push_back 0x007C5080, emitted by 0x007C5110.

**Names.** NAME_FIXES.tsv (queued `acctB_b13b1`): 0x007C5080's landed leaf spells `U?$allocator`; FableWin.pdb 0x02714F50 and
reloc_bindings spell `V?$allocator`.
