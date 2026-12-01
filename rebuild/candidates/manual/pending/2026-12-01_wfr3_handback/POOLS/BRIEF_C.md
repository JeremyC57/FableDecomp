# wfr3 closure pools (2026-12-01): close split_fixable targets whose own self is already the PDB name

Owner order (2026-12-01): "focus on quickly and efficiently getting through the naming queue. I want fast accurate progress."

## Your pool
`/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfr3/pools/C<nn>.tsv`: one line per UNIT (a connected set of targets and the landed binder rows that spell them).
Columns: unit, targets, binder_rows, class family, fix kind, the targets' PDB spellings, the current spellings with witnesses.
Every target's own row already defines its PDB spelling. A target closes (split_fixable -> agree_pdb) when every binder row in its unit
spells the call / reference / slot exactly as the PDB spelling. **The work is the binder rows; target rows stay untouched.**
The pool was built from the tracker at HEAD b64c6d6203 minus HOLDS, open claims and account-B rows; re-check each unit before you start it.

## Per unit, cheapest route first
1. **Rename inside the binder's row-local model** (name, access, const, virtual letters, parameter types of a declaration only; no new
   member, vfptr or layout change) when NO engine header serves the callee's class: R522-7, a rename. Most `access` and
   `standin_alias` units are this.
2. **Port the binder onto the engine header** (`rebuild/include/engine/<Class>.h`, `stlport/fable_containers.h` for std
   containers) when one serves: a row-local model of a class that has a header is never kept (wfb1 0x0088E340, wfr1 0x0051DF80).
   STL families: the call becomes the header template's instantiation (precedent rows 0x004DF9CC, 0x005BC0D3).
3. **Header lane**: the header lacks a declaration the binder needs -> FOLLOWUPS.tsv (header, class, exact declaration) and the unit
   is `header_lane`. Do not build a row-local model to dodge it.
4. Anything else (identity in doubt, folded address NF520, the binder's own self needs research) -> `held` with the one reason.
Spend at most two probes on a unit; then move on. Yield matters more than finishing every unit: hand back what is clean.

## Gates (batch-level where the digest allows)
RULES_DIGEST.md gates for every landed unit: vland HEAD v new both modes (binder rows: RELOCATION_MATCH / MATCH, test PASS), leaf
raw-equal or masked-equal with the moved relocation stated, `.drectve` equal, name_gate no worse, purity genuine, pk_all --leaf on each
new object (no leaf-referenced NEQ; R524-1 for gained copies; EQ_AMBIG equal lengths = EQ), definer link (planted control stated first),
old-spelling census for every TABLE delete (EVERY landed emitter; a pair still emitted is a HAND rewitness), apply_table --dry
(multi-target stays 21), ONE tracker dry run per batch with EXPECTED_MOVES written first (0 new splits), T3_PULL for every T3 line
naming a batch row or relocation target in any column. laymove only where a port changes a modelled layout.
**Rename-only rows** (HEAD and new objects equal under a map of undefined symbols only, R521-1): state the object-map proof per row.

## Speed
- Only two agents run at once in this workflow, so you may run **two** compile jobs at a time (never more), each under `timeout 900`.
- Lock each binder row before you edit it (naming_batch/lock.sh, owner = your porter id); a lock held by another owner: skip the unit.
- One batch dir `batches/C<nn>` (at most 50 rows), land_scripted shape per the digest; RESULTS verdict `ACCEPT`; EXPECTED_MOVES only
  real moves; relabel.tsv only if a catalog label changes; DESCRIPTIVE.tsv for any spelling in no PDB set (should be none here).
- Read `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfn4/BRIEF_COMMON.md` top section for HEAD, paths, disk and the latest rulings; skip its pool descriptions.
