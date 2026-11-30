# PLAN2 (2026-11-30): the whole naming queue, fastest fixes first

The owner asked for "a full comprehensive updated plan based on fastest naming fixes first", written by a Fable agent framed as an
expert game reverse engineer. The coordinator adopted it on 2026-11-30, after the checks below. It replaces sections 3 to 6 of
`docs/pipeline/NAMING_QUEUE_PLAN.md`.

- `PLAN.md` is the plan: packages P0 to P14 and H, the schedule for two agents, tooling, and rulings RP-1..9 as ruled.
- `INVENTORY.md` has the arithmetic, and `SAMPLES.md` the measurements behind the yields.
- `FUNCLET_PARENTS.tsv` is RP-1's expected address list. `T3_STALE_CANDIDATES.tsv` is P0c's list.
- **`tools/`:** `classify.py`, `package.py`, `report.py`, `mkinv.py` and `common.py`.
  - Run them in that order on a fresh `naming_status.py --dump-rec` to rebuild INVENTORY.tsv. Its `package` column (column 3) is the
    selector for every brief.
  - INVENTORY.tsv itself (6 MB) is not committed: it goes stale at every landing.
- **Pinned:** the counts are from commit `0b668bb5c9` (agree_pdb 32,040, open 21,087).

## The coordinator's checks before adoption
- The packages partition OPEN.tsv exactly: 21,087 addresses, each once, and none is TBD.
- Each package names a selector, recipe, yield basis, depends-on, stop rule and byte risk.
- **The 1,031 unlanded open addresses need no new row.** Each closes by editing landed emitter, binder or caller rows (PLAN.md section
  2).
- RP-1's PDB grep: `__ehhandler$` and `__unwindfunclet$` occur 0 times in each of the three name sets.

## Rulings (coordinator via the advisor)
- **RP-1 yes, with a parent condition:** 92 funclets close now; the rest close with their parents.
- **RP-2 yes:** the slot-honest line is a lower bound.
- **RP-3 deferred** to phase 7.
- **RP-4 yes,** with a name screen.
- **RP-5 deferred** to phase 6.
- **RP-6 yes.**
- **RP-7 yes,** from phase 2.
- **RP-8 yes,** after the five-pair sample.
- **RP-9 no:** the NUISystem branch goes to HEADER_QUEUE.

## Measured against the plan
- **P1 "yes" pairs (NF526):** 5 of 41 gated, against the plan's about 38 (14 abstract on the screen config, 15 with no vftable
  emission because the only constructor is out of line, 3 leaf differs, 3 held, 1 false pair). P1's opt-in rate is measured by NF528's
  `MACRO_YIELD.tsv`.
- **P2 port_onto_header candidates (NF527):** 16 of 28 ported on the CPersistContext_Transferable* family, against the plan's 82%.
  The 12 misses needed a callee respell (6), a CItem default ctor (2) or STLport Resize calibration (4). 173 of the remaining candidates
  are `??_E` / `??_G` destructor rows that need their own pilot (R507-2), and NF528's NF526-1 probe decides whether they are ready.

## P0a run (2026-11-30, coordinator)
- **The rule:** `naming_status.py` closes an EH funclet / `__ehhandler` thin row as agree_std (kind funclet) when its parent is closed.
  - The row's only code is one `#include` of the parent named in its `(parent @ 0x...)` header.
  - The parent counts as closed at agree_pdb, agree_std or agree_descriptive.
  - The rule writes `FUNCLETS_DONE.tsv` and its own SUMMARY line.
- **Expected moves**, written before the run: `P0A_EXPECTED_MOVES.tsv`, 106 rows (92 agree_unverified, 14 agree_descriptive).
- **Result:** exactly those 106 moved, with 0 unexpected moves.
  - 1,245 of the 1,355 funclet rows wait on open parents.
  - agree_std 5,235 -> 5,341, and agree_pdb is unchanged at 32,081.

## P0c run (2026-11-30, coordinator)
- **Closed:** 157 T3 lines of kind port / standin_alias port / self respell / catalog. Each line still matches its tag, none of its
  addresses is in OPEN.tsv, and none is in PLAN2's wrong-binder set.
  - They are kept in `naming/T3_CLOSED_P0C.tsv`. The queue goes from 3,606 to 3,449 lines.
  - Tracker: 0 status moves.
- **What it freed:** 1 of the 118 T3-screened port_onto_header targets (NF525's screen plus NF527's 7).
  - So the other 267 stale-candidate lines (debt, pick-any, cluster, identity kinds) are not worth a per-line read now.
  - A T3 line that reappears as a binder is reopened.

## Owner override (2026-11-30)
- Two naming agents at all times. Header rounds (package H) run only when the owner asks. HEADER_QUEUE items wait until then. A naming
  agent that finds a needed header change writes it to FOLLOWUPS, and the coordinator queues it.
- **P1 opt-in pairs (NF528):** 15 rows from 161 pairs (the plan priced 64 to 129), and the pool is exhausted. The remainder needs
  header work (69) or ctor ports (47). The naming-only pools are thinning; the largest left is NF530's slot-named self respells.
- **Owner, 2026-11-30:** "once naming only work is done, do the rest". Naming-only pools first; then HEADER_QUEUE rounds, P7 ctor
  ports and the rest, without waiting to be asked again.
- **`??_E` / `??_G` destructor pool (NF529 item 2):** 15 rows from 93, and the pool is exhausted. Of the 70 not ported:
  - 38 emit no vftable, because the class's ctors are out of line (P7);
  - 9 hit a strong duplicate ctor (HEADER_QUEUE, NF530-6);
  - 3 are fold proofs (P3, NF532);
  - the rest are abstract-class harnesses, leaf differs, size asserts and timeouts.
- **Naming-only pools left:** P6 / P4 (NF531 takes `klass >= "CF"`, NF532 below) and P3. When both report a batch under 15 rows, the
  header rounds start.
- **NF531:** P6a (slot forwarders whose landed siblings already sit on the engine header) gave 9 of 9, so the selector for P6 is now
  "a landed sibling on the header", largest family first. The P4 `_Methods` shape gave 0 of 16 as a rename; those rows (F531-4, 12
  listed) move to P5a. NF531 stopped on budget, not the stop rule, so the `klass >= "CF"` half continues with NF533.
- **P3 fold proofs (NF532 sample):** 0 of 5 equal, stop rule met. P3 leaves the naming lane: its rows are header items (F532-11) or
  respells to their own class (F532-10). The CCreatureAction ctor family gave 3 of 53 (P7). Below `CF`, about 85 P6 retypes on
  sibling-on-header families remain unprobed: NF534.
