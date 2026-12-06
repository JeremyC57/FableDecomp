# Agent DEF19 (2026-12-06): PRIORITY def20, the NUISystem slot family (worktree wt_DEF19, HEAD e43d3eaaab)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/s1 | 0x0041C640 OnActivate, 0x0041C650 OnDeactivate (FableWin only: one PDB set), 0x0041C580 CObserver::SetPreventObserving (was `T::Set`, catalog `vfunc_7`), 0x0053FC00 CScrollingViewport::GetScrollingSpeed (was `T::Get`, `vfunc_144`), 0x0052EBB0 ChangeZoom, 0x0052EC60 ChangeColour, 0x005309E0 HasChild, 0x0052E6B0 ResetState (was free `CComponent_ResetState`) | **READY** |
| runs/s2 | 0x0041C5E0 ChangedStateLastUpdate, 0x0052C8B0 CChangingStateComponent::IsZoomIndependent (was `IsStateFlag40Independent`), 0x0052EC20 ChangeZoomDelta, 0x0052F3E0 GetRenderLayer, 0x005304C0 FindComponent, 0x00530530 HasStateInChildren + TABLE_CHANGES delete (made-up `IsIndependentByDefault40` binder onto 0x0052F1B0) | **READY** (--release-t3 nf378) |
| runs/s3 | 0x00530460, 0x00530610, 0x00530780, 0x00530830, 0x005308F0 (the finders) | **READY** (--release-t3 nf378) |
| runs/s4 | 0x005309B0 ExecuteActions (was `vfunc_131`), 0x00533BA0 AddChildFront + TABLE_CHANGES add (vector insert -> landed 0x00535B10) | **READY** (--release-t3 nf378) |
| runs/s5 | 0x00530690 CanScroll | **READY** |
| runs/s6 | 0x00531E50 AddActionIAmParamOf + add-only NUISystem_CComponent.h opt-in | **READY** |
| runs/b1 | ONE UNIT: 0x0052C780 CChangingStateComponent::InternalChanged + 0x00554110 CMorphingSprite::InternalChanged + TABLE_CHANGES delete (CSprite binder) | **READY** |
| runs/cp | 0x0052E9C0 CComponent::ChangePosition + 0x0055B9F0 CDraggable::ChangePosition | **READY pending RULINGS_NEEDED line 1** (0x0052E9C0 ends split_fixable: the QAE binder from 0x00537956 stays) |
| held | 0x00530F30 / 0x00531000 (pk NEQ list COMDATs, ruling line 2), 0x0054E980 (pk NEQ __find, ruling line 3), 0x00537956 / 0x0052EEC0 / 0x00531BA0 not attempted, scope 2-4 not started | HELD.tsv, held/ |

27 rows READY: every one strict (STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS, pk 0 new NEQ vs HEAD (s3's two string finders
drop a HEAD NEQ), relsym 0 (except s4's 0x00533BA0: 1 unbound insert symbol, closed by its TABLE_CHANGES add, not re-measured), no RELOC_IDENTITY
(WARNs: s2 0x0052C8B0 STANDIN_LEAF and b1 0x00554110 RELOC_NAME, both from catalog names the runs' relabel.tsv fixes), no ??_7 emitted, ppcheck same, stale 0, land_check rest PASS except the T3 nf378 holds (release them).
Each body was compared instruction-for-instruction with displacements (gen/cmpfull.sh) before grading.

**Slot conflicts:** of SLOT_CONFLICTS_not_applied.txt's 29 lines + 0x0041C580's queued line (30), **24 become applicable** with these runs
(DERIVED_APPLICABLE.tsv: slotscreen over the post-state self_symbols / reloc_bindings; witness column `-`/placeholder: the lander derives the
real witnesses). Still conflicting: 0x0052E9C0 (binder from 0x00537956), 0x0052EEC0, 0x00530F30, 0x00531000, 0x00531BA0, 0x0054E980.
**EXPECTED_MOVES** (per run; measured once with all eight runs' SELF_SYMBOLS, TABLE_CHANGES, relabel, the s6 header and the 24 derived lines
applied; trk/base v trk/post3 rec.json): 28 moves = 18 agree_unverified->agree_pdb, 7 standin->agree_pdb, 0x0052C780 split_unknown->agree_pdb
(b1), 0x0052F1B0 split_fixable->agree_pdb (s2's binder delete), 0x0052E9C0 split_unknown->split_fixable (cp). Run alone, b1 / cp still move the
same (their callees' new selves resolve through the PDB name sets; graded at worktree HEAD).

**Landing order:** s1, s2, s3, s4, s5, s6 (independent of one another; s2/s3/s4 with `--release-t3 nf378`); then b1 (one unit; after s2 is
fine but not required), then cp (after the ruling). The coordinator closes nf303 line 555 (0x0052F1B0) by hand with s2 (its binder issue
is the deleted line; 0x0052F1B0 is not a run row).

**T3 lines ported:** nf378 lines 2813 (0x0052EC20, s2), 2814 (0x0052F3E0, s2), 2815 (0x00530460, s3), 2816 (0x005309B0, s4); nf303 line 555
(0x0052F1B0 binder, s2). No other T3 line names a run address (grep of every address incl. 0x00535B10 / 0x0052F1B0).

**Headers:** only engine/NUISystem_CComponent.h (s6, in my set per BRIEF_DEF19; not in BRIEF_BEH23.md's set): add-only
FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF (#ifdef / #else keeps the opaque line). hdrcheck2 default=same, pre-existing macros same;
640 landed includers preprocess identically (0 differing). No other header touched; rows use existing opt-ins only
(FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CBASICSTRING_COMPARE_BODY, FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE, and for the held 0x0054E980
FIND_RANDOM_DISPATCH / NOINLINE_BODY / CENGINEPRIMITIVEHANDLE / CIVCOUNTEDPOINTER). NUISystem_CMorphingSprite.h includers' two defines
(FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE, FABLE_RETAIL_DEF_CLASS_BASE) copied from the landed ??_E/??_G rows.

**Names:** all PDB spellings from egor/fablewin/egod name sets (x/targets.tsv: unique prefix match per conflict line); OnActivate /
OnDeactivate are FableWin-only (one PDB set, used as proven). NAME_FIXES.tsv lists all 27. relabel.tsv per run fixes the manifest names /
modules (vfunc_7/131/138/144, IsStateFlag40Independent, bare `CComponent` / `CChangingStateComponent` modules); auto-re-candidates not checked.

## Census (who emits the old spellings)
Retail scan (gen/xref.py): only three direct code references to the 30 addresses (0x005379CB and 0x0055BA04 call 0x0052E9C0; 0x00554127 jumps
to 0x0052C780); the rest are 1,168 .rdata vftable slots. clang -O0 nm over all 271 landed sources naming a method + its old class token
(x/clnm_all.tsv): every old self spelling is emitted only by its own row, plus the two reloc_bindings binders (0x00537956, 0x0055B9F0 ->
0x0052E9C0 QAE; 0x00554110 -> 0x0052C780 CSprite) and IsIndependentByDefault40 (0x0052C8B0 only). 13 sources failed clang (CTCInventory* /
frontend rows naming FindChild etc. through the shared headers); they were not cl-scanned.

## Recipes
- Most NUISystem rows port by deleting the row-local model and defining the member over the shared header: the header's slot order, member
  offsets and inline STLport bodies reproduced retail first time for 22 of 27.
- `bool` results built as `mov eax,1 / xor eax,eax` come from `return a && b;` (not if/return true).
- CCharString by-value finders need FABLE_RETAIL_CCHARSTRING (inline ==); FindChildNonRecursive reads the child's Name member (retail does not
  call the virtual GetName) and needs FABLE_RETAIL_CBASICSTRING_COMPARE_BODY for retail's register choice.
- pk catches template COMDATs the shared STLport header emits with O2 bodies where retail's copy (bound in reloc_bindings) is out of line:
  use the existing *_OUTOFLINE declaration opt-ins where retail calls it (AddChildFront); where retail inlines it, it is a ruling (held rows).

## Caveats
- s6, b1 and cp were graded with the s6 header in the shared overlay $A/HEADERS (harmless: default=same, 640 includers 0 differing).
- The IsIndependentByDefault40 census: x/clnm_all.tsv shows one emitter, HEAD 0x0052C8B0 (s2 ports it).
- EXPECTED_MOVES models the 24 derived slot lines and the s4 add only, not other leaf-derived lines the lander may add.

## Process
No git; wrote only under $A; every compile / grade / land_check waited on LANDING_IN_PROGRESS (BEH23 landed 18:18 during my work). I stopped
my own processes twice (`pkill -P <my grade/lcall pid>` + kill of that pid: the s2 grade to rename test models, and land_check before
regrouping runs); nothing else was killed. Workspace: runwork lvw dirs and tracker sandboxes deleted; trk/base + trk/post3 rec.json kept.
