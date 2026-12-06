# Agent BEH23 (2026-12-06): behaviour lane after BEH22 (worktree wt_BEH23 = HEAD 46ec71e054)

Tools: BEH22's tools/ copied, with paths repointed to agentBEH23 / wt_BEH23 and the claim tag set to BEH23. New tools:
- `syncsrc.sh <run>`: mirrors rows/ into `<run>/src/compiled/...`. A thin row's `#include "../src/compiled/..."` resolves through
  HOVL=`<run>/HEADERS` to the run's owner, not to HEAD's. Without it, 0x005297D0 graded LEAF_MISMATCH at this HEAD.
- `headrec.sh`: rebuilds trk/rec.json (naming_status on a shadow of HEAD).
- **git disclosure:** as BEH22. naming_status runs with the `nogit` shim. `lcpre.sh` drops the shim only for land_check's own read-only
  `git show`. I ran no git command myself.

## Landing order
1. **rsN (READY; keep its src/ dir: the thin row reaches its owner through HEADERS/../src)**: 0x00838530 CThingNoise ctor, 0x00838740 thin `??_GCThingNoise`, 0x00838560 slot-36 respell.
   - Headers: CThingNoise.h `_OVERRIDES` only (add-only).
   - Grades: RELOCATION_MATCH x2 + MATCH, all PASS. vtgate2 GATE2 OK. pk 0 NEQ. hdrcheck2 `=same`; includer proof 12 / 0 DIFF.
   - land_check pre: no-claim PASS; the claim copy fails only on the claim line.
   - EXPECTED_MOVES: 5 lines, measured with the 8 slotscreen-kept derived ??_7CThingNoise lines.
   - No address gets a second spelling: 0x004C9030 loses the made-up `N_004c9030` ctor and gains nothing, because IAE is already tabled there.
2. **u4C9030 (HELD)**: the rest of the unit; `stage/u4C9030/README.md` has the open list.
   - rsC, rsPC, held_dtor, 0x004CD3E0 and 0x006A5D50 / 0x00836A50 are graded RELOCATION_MATCH PASS at this HEAD.
   - Still missing: the Create port (0x008385B0) and the 0x008367B0 cascade.
   - Two GATE2 BADs are explained in RULINGS_NEEDED: 0x00836A50 equals HEAD; 0x006A5D50 is a R-LINKORDER-1 copy.

T3: rsN closes no line. Of nf310 line 1016 (0x004C8310), the 0x00838740 binder is done (rsN), and the 0x004CD3E0 / 0x006A5D50 / 0x00836A50
binders are graded but held. nf310 line 1030 (0x00836A50) is graded; its land waits on ruling 1. nf437 (7 rows) does not close: 0x008385B0
is not ported. No nf374 line names a unit address at this HEAD (rsV closed the 0x005296B0 one). Scope item 2 (beh_unlanded.tsv) was not
started.

## Recipe notes
- **The table is not a census.** `reloc_bindings.tsv` lists 0x00836A50 as the only 0x004C8310 binder and has no line for 0x008367B0's QAE call.
  Scan retail with `callers.py` and read each object's relocations (`pairs.py`) before claiming "every binder binds X".
- **??_GCThing calls `operator delete[]` (0x00BFEB1C) inline.** CThing::operator delete (0x004C73B0) is `delete[]`, and the ctor's TU
  inlines it into the ??_G. Without the body there, the ??_G binds `??3@YAXPAX@Z` -> 0x00BFEB1C, which gives RELOC_IDENTITY. A
  masked-byte vtgate2 / pk check does not see this; only vland's relocation check does.
- **A dtor-TU ??_G is not the retail copy.** Defining ~X in a TU makes that TU's ??_GX inline it. 0x006A5D50 gives 81 bytes v 28, the
  held_rsVd DEBT shape. Only the ctor TU's copy is retail's.
- A binder respell on a local model (an access fix only) still fails strict headers (HEADER_POLICY): T3's "stand-in class: port" rule.
- CThingNoise has no destructor in any PDB set; the HEARING branch's `virtual ~CThingNoise()` is not retail.
- trk/rec.json (naming_status on HEAD 46ec71e054) was deleted at hand-back to save disk; `tools/headrec.sh` rebuilds it.
