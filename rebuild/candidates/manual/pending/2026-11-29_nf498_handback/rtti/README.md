# NF498 item 2 (R496-6): rtti-vtables.tsv regenerated

## Command
`crawl/rtti.py` hard-codes the Windows exe path and writes into the repo. `rtti498.py` is a copy with two lines changed: EXE comes
from `FABLE_EXE` and OUT from `RTTI_OUT`. The logic is untouched.

    export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh
    RTTI_OUT=<dir>/rtti-vtables.tsv timeout 900 python3 rtti498.py --write
    # TypeDescriptors 2558, CompleteObjectLocators 2665, vtables 2665, virtual function slots 13993 (unique targets)

At the coordinator's desk the equivalent is `python3 tools/decomp_pipeline/crawl/rtti.py --write`, with the two path constants set
(or the same two-line env patch committed).

## Result: identical to the committed file
- `rtti-vtables.tsv` here is byte-identical to `rebuild/manifest/rtti-vtables.tsv`: same sha1 (84f7aa479c98...), and `DIFF.txt` is
  empty. There are 0 lines added and 0 changed.
- So there is nothing to land as a `tools:` commit for the file itself.
- The only commit worth making is the env-path patch: it lets the lane rerun the generator without editing the script.

## Why the committed file is partial (by construction, not stale)
- `build()` keeps `slots.setdefault(fn, (cls, vt, idx))`: **one row per function address**, labelled with the first vftable in
  .data / .rdata order that holds it.
- Retail has **74,922 (vftable, slot) pairs** over 2,665 vftables. The file shows 13,993 of them, one per unique function.
  - 1,525 functions appear in more than one class's vftable (inherited slots, ICF-folded stubs).
  - The file names only one class for each of them.
  - For an inherited slot, that one class is often a derived class rather than the class that defines the slot.
- Other limits:
  - Only vftables with a Complete Object Locator are found, so the no-RTTI script vftables of R496-3 are absent.
  - Template class names are cut to the base name (`demangle_class`).
- `rtti-vtables-full.tsv` (from `rtti_full498.py`, the same walk with no setdefault) lists every pair. Its extra columns are the COL
  offset (which subobject the vftable belongs to), the TypeDescriptor name, and how many slots point at that function. There are no
  bytes, only class names and addresses.

## Tracker movement: none, by construction
- naming_status.py does not read rtti-vtables.tsv. Its rtti_identified / rtti_conflict statuses come from
  `ghidra_out/labels_rtti_port.tsv` + `labels_rtti_port_dtors.tsv`, which `tools/rtti_port_all.py` / `rtti_port_dtors.py` generate
  from the FableWin donor.
- A sandbox run with the regenerated file overlaid (`work/st_rtti`) against the same snapshot (`work/st_base2`) gives 0 address
  moves: rtti_identified 2,302 -> 2,302, rtti_conflict 98 -> 98, 0 new splits.
- The file's readers are the agent and family tools: access_fix490 (R488-3), research490, dtorid485, vslot, crawl/name_gapscan,
  families/fam*.py and chunk_pool.
- For those readers the full slot list matters. 281 open addresses sit in more than one class's vftable. For them the committed
  file can fail R488-3 ("a slot naming the self's own class") or R490-4 ("the base's own vftable lists a different address at that
  slot") when the self's class is not the first vftable in .rdata order.
- Suggestion (R498-1): commit `rtti-vtables-full.tsv` next to the old file as `rebuild/manifest/rtti-vtables-full.tsv`, and point
  the R488-3 / R490-4 checks at it.
