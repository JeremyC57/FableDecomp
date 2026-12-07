# Agent DEF30 (2026-12-07): the def lane after DEF29 (worktree wt_DEF30)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/nf | scope 1: the landing def29_su NAME_FIXES respells as ports: 0x0053E8B0 CMenuEntry::GetActions, 0x00535FBE ShareData<CListArrow>, 0x0053C94A / 0x0053C965 STLport _List_base<pair<long,long> > ctor / dtor, **+ 0x0053C8A9** its clear (5 rows; the fifth is forced: the respelt ~_List_base references the STLport clear spelling, relsym flagged it unbound; one unit with 0x0053C965, TABLE_CHANGES add) | **READY** (strict MATCH x1 / RM x4 PASS; pk 0 NEQ; relsym = the table add; vtgate none; ppcheck same; 3 moves; land_check pre PASS after the claim check) |
| runs/pe | scope 3: CMenuEntry::ProcessEvent 0x0053D200 port; add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS` (ProcessEvent override, GoForward / GoBackwards slots 155 / 156, extern g_MenuTimer 0x013B8AA0); 3 made-up global binder deletes | **READY** (strict RM PASS; pk 0 NEQ; relsym 0; hdrcheck2 =same, includers 48 rows 0 differing; ppcheck same; 1 move; land_check pre PASS after the claim check) |
| held | 0x0053DDD0 GoBackwards, 0x00587A41 DeleteMenuComponents, campaign runs 4-5, 0x0062A180, CWorld rows | not attempted (context): HELD.tsv |
| runs/ss | scope 2: CList::SaveState 0x0053852B (R29-2) = DEF29's run with the size pragma moved after the includes | **READY pending R30-1** (strict RM PASS; pk 0 NEQ, every gained pick-any copy EQ incl. _M_decr 0x0041C7B0; relsym 0; ppcheck same; 2 moves after nf; land_check pre PASS after the claim check) |

## Landing order
nf, then ss, then pe (ss's RELOC_NAME warnings are the catalog labels nf relabels; each EXPECTED_MOVES is measured after the runs before it).
They share no row and no table line. nf's 0x0053E8B0 includes engine/NUISystem_CMenuEntry.h, which pe changes add-only: nf's and ss's six rows
preprocess identically with and without pe's header (runs/pe/evidence/PP_NF_SS_WITH_PE_HEADER.txt). ss needs nf first (catalog labels,
and its moves are measured after nf). If R30-1 is not granted, ss stays held and the coordinator can land nf then pe: pe touches only
0x0053D200 and the three 0x013B8AA0 / 0x013B8AA8 / 0x013B8A98 deletes, so its one move (0x013B8AA8) is expected independent of ss (not
measured as nf + pe). All three stop at the claim check (the coordinator adds the DEF30 claim line). Catalog flags (no
FLAGS.tsv). Only pe changes a header (engine/NUISystem_CMenuEntry.h, add-only; NUISystem headers are the DEF set, BRIEF_BEH36's chain names
none). DESCRIPTIVE_NAMES.tsv: ?g_MenuTimer@@3NA at 0x013B8AA0 (pe).

## Findings
- **Pick-any copies and the size pragma's position.** VC7.1 compiles a header's non-template inline members (here
  std::_List_iterator_base::_M_incr / _M_decr / operator!=) at the optimisation state in force where they are defined: with
  `#pragma optimize("s", on)` before the includes they compile /Os (`mov eax,[eax+4] ; mov [ecx],eax`), after the includes at the file's /O2
  (`mov edx,[eax+4] ; mov [ecx],edx`), which is retail's kept copy at 0x0041C7A0 / 0x0041C7B0 / 0x0041C7C0. Template members instantiated
  by the row (the list<pair<long,long> > insert / ctor / dtor) keep the /Os form either way, and the leaf is unchanged. So the R29-2 NEQ
  disappears without a waiver (RULINGS_NEEDED R30-1). The landed rows that carry the 18-byte `??9` NF532-4 waiver hash (0x00536C64,
  0x00536B22, 0x0042B707) could probably reach EQ the same way; not touched (out of scope).
- 0x0053C965's split stays after nf + ss: 0x006DB7E0 (and 0x0056FC5D's model) bind the made-up ??1CPickupList@@QAE@XZ there; CPickupList
  is NUISystem::CListState (CList slots 159 / 160 SaveState / RestoreState): NAME_FIXES.tsv.
- GetActions is an in-class inline member in retail (Ego_r ui_menu_entry.obj 35, after ~CMenuEntry with IsClickable 34 and ??_E 36); the
  port defines it out of line, as the landed IsClickable 0x0053E8A0 (same bytes).

- CMenuEntry::ProcessEvent: the && chain on PParent re-reads it into eax then ecx; naming the parent list once through a conditional over the
  type test (`CList* list = PParent && PParent->GetType() == UI_TYPE_LIST ? static_cast<CList*>(PParent) : 0;`) gives retail's direct ecx
  load (HEAD needed a made-up inline accessor for it). Slots 155 / 156 are GoForward / GoBackwards (HEAD called them OnUnselected / OnSelected).
- For the next agent: GoBackwards 0x0053DDD0 can reuse FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS (its self ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ
  is declared there) and should read g_MenuTimer (deleting its made-up ?LastMenuTime_013b8aa0@NUISystem@@3NA, which leaves 0x013B8AA0 one name)
  and CList::GetPreviousSelected() for 0x013B8A98 (its ?MenuStack_013b8a98 spelling). GoForward 0x0053D720 (landed, row-local model) is
  the same kind of port.

## Process disclosures
No git (the no-op shim only on PATH for trk.py; land_check ran without it). Wrote only under $A. A census attempt compiled three landed
HEAD rows through gen/cl1.sh; cl ran past its 300 s timeout on two of them (no object), so I stopped that background task of mine
(TaskStop) and checked no cl / wine child of mine was left; the census is DEF29's compiled one, re-cited (runs/ss/evidence/CENSUS.txt).
The repo HEAD moved during the session (reloc_bindings differ from the worktree by 21 lines, none touching my rows' targets or witnesses);
stale.sh: orig/ of nf and ss equal the repo's rows and tests; the five headers my rows read equal the repo's. land_check pre re-run at the end on nf / ss (after the HEAD move) and pe: PASS after the claim check x3.
