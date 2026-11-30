# NF555 landing (2026-11-30): eight retype / header-port rows, the F553-1 Open binder respell, two callees close

The hand-back is in `pending/2026-11-30_nf555_handback/` (VERDICTS.tsv, FOLLOWUPS.tsv, RULINGS_NEEDED.tsv). Rulings NF555-1..5 are in
BRIEF_NF_BATCH.md. Batches: `_b1/` (this one) and `../2026-11-30_landing_nf555_b2/`. 8 rows; agree_pdb 32,488 -> 32,497 (9 moves:
the 7 rows that close plus callees 0x00434840 and 0x0082E600). Landed with `land_all.sh` against NF554's post rec dump.

## Runs
- **B1 (6 rows):**
  - 0x0066EA46: F553-1, the `_Methods` Open binder respelled through the landed FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS opt-in (NF555-3);
    closes 0x00434840. TABLE delete of the `_Methods` Open line (the PDB pair is already tabled from 0x00787C35).
  - 0x009B9570: onto CStringParser.h's CALCINQUOTES_DECL opt-in.
  - 0x0041D03C: CRenderContext* -> CIEngine& (NF555-1: forward-declared only, so no reach-in).
  - 0x0042DBFA: onto CNewFrontendGameComponent.h + CEngineInterpolationInfo.h.
  - 0x00820F80: C2DBoxI -> forward-declared CScriptedMapBrushInit, return by reference (NF555-2); the ctor callee 0x0082E600 is
    respelled to its landed self and closes. TABLE replace of the C2DBoxI ctor line.
  - 0x0047034B: onto CSoundMap.h / CDataOutputStream.h / CDefString.h, borrowing FABLE_RETAIL_CCREATUREDEF_TRANSFER (NF555-4, debt;
    F555-10 gives CDefString.h its own opt-in).
- **B2 (2 rows):** 0x006D4DB0 onto CTCFollowed.h + CThingAICreature.h; 0x00812F20 onto CTCCreatureGroup.h + CThingAICreature.h with
  STLP_TREE_MFIND_NOINLINE, reaching 0x00812790 by the `??$_M_find` spelling 0x00813010 already binds (NF555-5). TABLE delete of the
  FindNode stand-in line.

## T3
nf287 94 and nf304 1030 closed into `naming/T3_CLOSED_NF555.tsv`; nf300 528 pulled and restored (F555-1).

## Not landed
- Held on evidence (5), header lane (7, F555-2..8), and 21 not probed: 10 multi-class type-model ports (third agent: HOLDS) and 11
  virtual class moves (per-class ports; 0x008A03F0 is NF557's pilot, the other 10 wait for it).

## Checks
land_all: pre / land / tracker (exactly the 9 expected moves) / pk (gained copies NOADDR, leafref n / reach n) / witness all OK.
