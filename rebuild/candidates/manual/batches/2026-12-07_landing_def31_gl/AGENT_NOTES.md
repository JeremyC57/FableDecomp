# Agent DEF31 (2026-12-07): the def lane after DEF30 (worktree wt_DEF31)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/gl | scope 1, one unit: 0x013B8AA0 = Ego_d `?GLastInputTime@CMenuEntry@NUISystem@@1NA` (protected static). ProcessEvent 0x0053D200 respell; GoForward 0x0053D720 and GoBackwards 0x0053DDD0 full ports (GoBackwards relabel vfunc_156 -> GoBackwards, new test); add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME` | **READY** (strict RM PASS x3, no warning; pk 0 NEQ x2, GoBackwards 3 gained list<CList*> copies symeq-identical to landed 0x0054AC90 (RN564-2 debt); relsym 0; no vftable; hdrcheck2 =same, 50 includers identical; ppcheck same; 1 move; land_check pre PASS after the claim check) |
| runs/dm | scope 2: CTCInventory::DeleteMenuComponents 0x00587A41 full port (ClosePCInventory form), no header change | **READY pending R31-1** (strict RM PASS; pk: HEAD's leaf-referenced NEQ gone, 1 gained unreachable NEQ HasTC symeq-identical to landed 0x00587847; relsym 0; ppcheck same; 1 move; land_check pre PASS after the claim check) |
| held | 0x006DB7E0 / 0x0056FC5D (scope 2 binders), campaign runs 4-5, 0x0062A180 and the CWorld rows | HELD.tsv, HEADER_REQUESTS.tsv |

## Landing order
gl and dm share no row, no table line and no header (dm includes no NUISystem_CMenuEntry.h); either order. Their moves are additive
(runs/dm/evidence/MOVES.txt: gl + dm = 0x013B8AA0 -> agree_pdb and 0x004855A3 -> agree_std, nothing else). Each EXPECTED_MOVES is measured
alone against the worktree. Both stop at the claim check (the coordinator adds the DEF31 claim line). Catalog flags (no FLAGS.tsv). If R31-1 is
refused, land gl alone. No HAND_TABLE_CHANGES (every table line is witnessed by a row of its own run). Only gl changes a header
(engine/NUISystem_CMenuEntry.h, add-only; NUISystem headers are the DEF set, BRIEF_BEH37 names none).

## Findings
- 0x013B8AA0 GLastInputTime: a protected static; all three users are CMenuEntry members, so it compiles with retail access (`@@1NA`). After gl
  no row uses DEF30's `extern double g_MenuTimer;` under GOFORWARD_BACKWARDS; kept (add-only), for the coordinator to drop in a cleanup.
- Ego_d also has `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` (protected); landed is `@@2_NA` (NAME_FIXES; not add-only).
- GoForward's sound is the misc-things def's +0x1A4, SoundError by engine/NUISystem_CUIMiscThingsDef.h (Transfer-derived asserts); HEAD called
  it a forward sound.
- GoBackwards' PC-style branch: `ChangeState(pc ? 0 : 6)` compiles branch-free (`setne / dec / and`); retail is if / else tail-merged into one call.
- DeleteMenuComponents' empty `case 1` is CurrentOpenMenu 1 = the skills screen (OpenPCSkillsMenu stores 1), whose close is a 1-byte function in
  Ego_r's tc_inventory.obj: defining it empty in the row reproduces the case; `case 1: break;` folds into the default (R31-1).
- vector<CComponent*>::push_back in a /Os frame-pointer TU on the shared STLport header emits a 140-byte NEQ _M_insert_overflow (reachable).
  The landed scaffolding opt-ins STLP_COPY_TRIVIAL_OUTOFLINE + STLP_FILL_N_FASTCALL + the three NUISYSTEM_CCOMPONENT SIZE_BODY / ALLOCATE_INLINE
  ones (0x005ACEDA's set) give retail's 137-byte copy and fill_n EQ. FILL_N_FASTCALL needs FABLE_FASTCALL (`rebuild_abi.h`) before the containers.
  Copy_trivial + fill_n alone: 135 v 137 and fill_n NEQ.
- CTCHeroExperience.h has no variant with the Ego_r member types (lists / vectors as opaque words), so ~CTCHeroExperience cannot emit STLport
  destructor spellings without a header change outside both lane sets (HEADER_REQUESTS).

## Process disclosures
No git (the no-op shim on PATH only for gen/trk.py; land_check ran without it). Wrote only under $A. Background compiles and land_check runs
were mine (waited on by PID or task). The coordinator landed during the session (LANDING_IN_PROGRESS seen once; my cl1 waited on it);
land_check pre was re-run on both runs at the end (stale check against the repo HEAD then). The gl GoForward header comment was corrected after
the first grade (592 -> 585 bytes, the oracle length); the new payload was re-graded (strict RM PASS x3) and the objects' code is unchanged.
