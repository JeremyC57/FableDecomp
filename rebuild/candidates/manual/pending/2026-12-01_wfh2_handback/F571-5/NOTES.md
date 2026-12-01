# WH2B F571-5 (wfh2): engine/CInventoryDef.h FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL

**Verdict: ready.** One unit, `UNITS/wh2b_f571_5/`, holds row 0x004554AA and names target 0x004554C6. Its gates and evidence are in its
README.md.

## Header
- NF571's ov/54aa hunk, re-applied onto the current repo copy (HEAD cce341f68e) after line 435, inside the class. It is add-only
  (8 lines) and guarded by a new macro that is unused elsewhere.
- The comment now names WH2B F571-5. It also states one requirement found here: the opt-in needs FABLE_RETAIL_DEF_CLASS_BASE.
  - Without it, CParentDefClassBase is the flattened, non-polymorphic model, and the virtual destructor would add a vfptr.
  - The header's own offset asserts catch that. The vt_nodcb probe fails with C2118 at lines 453-456.

## Row
- The `#pragma optimize("s",on)` now follows the include (F519-3). NF571's draft had it first, so this form was graded fresh.
- vland: RELOCATION_MATCH in both modes, both sides; 0 strict-header warns either side. The HEAD leaf-name fallback WARN goes with the new `// Leaf:` line.
- The other edits are a `// Leaf:` line (the same self the tracker already holds) and the comments.

## Discriminator check
- The pitfall: without the declaration, the qualified destructor call still compiles and binds the same name. VC7.1 then emits a wrong
  implicit-destructor COMDAT, so the name alone does not prove the overlay was used.
- The proof is that the new object leaves `??1CInventoryDef@@UAE@XZ` undefined.
- The overlay control shows both cases (includers/overlay_control.txt).

## Not this item, follow-up only
- 0x004554AA's self is still the free stand-in `?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z`. The tracker
  says to emit `??_GCInventoryDef@@UAEPAXI@Z`, and name_gate's one remaining FAIL is this, also in HEAD.
  - That needs the class vftable emitted in the row's TU, which is a separate port item.
- The HEAD test prints a stale label (CLandscapeBackgroundPatch_004554aa_TEST PASS); it is unchanged.
- T3 nf481 line 3348 (family) still lists 0x004554AA as reverted at landing. It is pull_and_restore in T3_PULL.tsv; the unit answers that part, and the coordinator may amend it.

## Tools
- tools/ is the F571-3 kit (WH1B lineage), retargeted to this folder.
- New or rewritten for this item:
  - job_v1.sh (payloads + vland);
  - job_c.sh (object gates for 0x004554AA);
  - job_g.sh (grade_src HEAD v new);
  - job_d.sh (equiv / includer sample / overlay control / definer link / vftable probes; its expectations were written before the run);
  - job_trk.sh (unit path).
- job_ng.sh ran with TRKBASE = the lwh1 base.

## Locks
- 004554aa (WH2B) was taken with the marker absent and released at hand-back (the take timestamp was not kept in LOCKS.txt). No other lock was taken.
