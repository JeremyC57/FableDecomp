# Agent DEF35 (2026-12-07): the def lane after DEF34 (worktree wt_DEF35)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/gu | 0x0056FC5D CTCInventoryExperience::GlobalUpdate onto CTCInventoryExperience.h (+ add-only GLOBALUPDATE, `#ifdef`-typed SPENDEVENT) | **READY pending R35-2** (nf288 text names the row as a binder): strict RM PASS, no warnings, relsym 0, ppcheck same, pk_all 0 NEQ (5 EQ), no ??_7, hdrcheck2 default + all macros =same, 68 includers preprocess-same; TABLE delete of the made-up ??1CPickupList line (R33-2); 2 moves; land_check pre stops at the claim check and holds(nf288); lcrest REL=nf288 PASS |
| scope 1 | 0x00D38F30 / 0x0050FA40 | **ruling R35-1** (evidence_r35_1/): no PDB spelling of any STLport `_Vector_base` exists; derived spelling + no-fold evidence + carrier census handed back; not built |
| scope 3 | 0x005F3BCF | **HELD, ruling R35-3**: six placeholder STL selves under the typed maps |
| scope 4 | 0x0047E07F, 0x0056BE00 / 0x00625ED0 | not attempted (context) |

## Landing order
gu only (no dependency on any other run). No HAND_TABLE_CHANGES (no table line witnessed outside the run), no T3_PULL (nf288 is edited, not
retired: R35-2), no FLAGS.tsv (catalog flags), no derived ??_E lines, no relabel (catalog name already GlobalUpdate / CTCInventoryExperience).

## Headers
- engine/CTCInventoryExperience.h (runs/gu/HEADERS, granted by BRIEF_DEF35; BRIEF_BEH42.md names neither it nor NInventory_CTCInventoryBase.h,
  grepped): FABLE_RETAIL_CTCINVENTORYEXPERIENCE_GLOBALUPDATE (declaration of the slot-26 override, Ego_r + FableWin UAEX_N) and
  FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT (Ego_r.pdb global struct ExperienceSpendEvent; the two members typed under `#ifdef`, the old
  byte arrays kept as `#else`; same offsets). Diff: runs/gu/CTCInventoryExperience.h.diff. Base equals the repo's (cmp).
- No other header changed. fable_containers.h untouched (R34-3 grant not triggered: no PDB name).

## Findings
- All three PDB name sets are Dinkumware: `_Vector_base` (STLport) has 0 hits anywhere, so "rename only on a PDB spelling" can never be met for
  any STLport base-class instance; the element type has to come from the PDB-named derived instance (R35-1).
- FableWin is a debug build (no inlining), so its scalar `vector<T>(size_type)` instances list every element type the code constructs that way:
  D, E, F, G, J, K, M; J (long) is the only one in the script-module COMDAT region; no int / pointer instance exists.
- Retail has two `_Vector_base(n,a)` bodies with the same instruction sequence at 0x0050FA40 and 0x004CD9D0: identical COMDATs were not
  folded, so the landed 0x0050FA40 comment "(ICF)" is wrong.
- The `??_Vector_base<void*>` spelling is both 0x0050FA40's self and bound at 0x00450E3A (witness 0x00477428; self `_Vector_base<float>`).
- 0x0056FC5D: Components[1] (CTCInventoryBase +0x0C vector) is the screen NUISystem::CList; slots 159 / 160 are its SaveState / RestoreState
  (CListState by hidden pointer), so the made-up CPickupList was the inline ~CListState. The two optimize pragmas must follow the includes
  (R29-2) or the _List_iterator_base inline members read NEQ in pk_all.
- Heads-up for the witness: after gu lands, the CTCInventoryExperience vftable slot 26 (0x0056FC5D) has a landed self with the UAE spelling;
  the landed ctors 0x0057832D / 0x0057846F (outside the run) emit that vftable from headers without the GLOBALUPDATE opt-in.

## Process disclosures
No git (the no-op shim only on PATH inside gen/trkrun.sh; land_check ran without it). One write outside $A: a sorted copy of
fablewin_pdb_names.tsv in this session's own scratchpad (/tmp/claude-0/s/925506524995/scratchpad/fw_sorted.tsv), deleted right after use.
Background jobs (mine, all exited before hand-back): grades, includer preprocess compare, tracker, land_check. LANDING_IN_PROGRESS never
observed. Grade dirs, tracker sandboxes and land_check work dirs deleted.
