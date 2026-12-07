# Agent DEF29 (2026-12-07): the def lane after DEF28 (worktree wt_DEF29)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/su | scope 1: CList::SetActionOnScrollUp 0x0053CE97 / SetActionOnScrollDown 0x0053CED4 + CCountedPointer<CAction>::ShareData 0x0053CEAE, one unit (the CList(long) TU); 1 made-up binder delete; **FLAGS.tsv /Gr x3**; add-only NUISystem_CList.h `FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS` | **READY pending R29-1** (strict RM PASS x3, no warning; cmpfn equal x3; pk 0 NEQ with /Gr; relsym 0; vtgate clean; hdrcheck2 =same; includers 188 rows 0 differing; ppcheck same; land_check pre PASS after the claim check) |
| runs/rs | scope 1: CList::RestoreState 0x00536C64 port; add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GETACTIONS` + NUISystem_CManager.h `FABLE_RETAIL_CMANAGER_SETRESTORING` | **READY** (strict RM PASS; cmpfn 130 v 130; pk 2 gained pick-any iterator copies, symeq-identical to the def27_lr / def28_cs waiver hashes; relsym 0; hdrcheck2 =same; includers 48 + 376 rows 0 differing; ppcheck same; land_check pre PASS after the claim check) |
| runs/ss | scope 2: CList::SaveState 0x0053852B port (existing opt-ins only; reverse_iterator walk of GPreviousSelected); 5 deletes + 3 adds (STLport list<pair<long,long> > spellings) | **READY pending R29-2** (strict RM PASS, 2 RELOC_NAME warnings from callee catalog stand-ins; pk: insert EQ, 3 gained non-leaf iterator copies, _M_incr / ??9 with the waiver hashes, `_M_decr` NEQ 8 v 8 with no HEAD twin found; relsym 0; ppcheck same; land_check pre PASS after the claim check) |
| held | 0x00587A41 / 0x0053D200 / 0x0053DDD0, scopes 3-4 | HELD.tsv (context) |

## Landing order
su, then rs, then ss (each EXPECTED_MOVES is measured after the runs before it; they share no row, header or table line). Both stop at the claim check (the
coordinator adds the DEF29 claim line). For su: run `pre` on the catalog flags, then set build_candidates.ps1 `CompilerFlags = '/O2 /Oy /W3
/Gr'` on its three rows (FLAGS.tsv, R27-1; measured: evidence/PK_catalogflags.txt v PK.txt), land. No relabel.tsv in either run (catalog names
already right; land_all.sh treats relabel as optional). After su + rs the three CList vftables have no CONFLICT slot left (rs evidence/MIVT.txt).

## Headers (overlay $A/HEADERS; each run's HEADERS/ holds only what it needs)
- engine/NUISystem_CList.h (su): +FABLE_RETAIL_CLIST_INLINE_ACTION_SETTERS (wraps the two setter declarations: in-class bodies under the
  macro, the old declarations under #else). No assert moved (pinned AT(118/120)).
- engine/NUISystem_CMenuEntry.h (rs): +FABLE_RETAIL_CMENUENTRY_GETACTIONS (nested in ACTIONPARAMS + ACTIONLISTS, slot 154 declaration) and a
  top-level `#error` guard when it is defined without those two (checked with clang). Assert already pinned AT(90).
- engine/NUISystem_CManager.h (rs): +FABLE_RETAIL_CMANAGER_SETRESTORING (FableWin one PDB set: used as proven, noted).
- All three are NUISystem headers (the DEF set since DEF19-DEF25 per BRIEF_BEH24-26), not in BRIEF_BEH35's set. CCountedPointer.h was granted
  but is not changed. Header bases equal /home/user/FableDecomp's.

## Findings
- **R28-1 resolved by placement, not by the operator= body.** VC7.1 /Os tail-jumps to `??4` from an out-of-line setter for every
  reference-returning operator= spelling tried (in-class, out-of-class `inline`, comma form, local reference, pragma placement, /O1, /Os,
  /Ob1, /Ob2, inline_depth); only `void operator=` or `__forceinline` expand there. A setter that VC7.1 compiles as a deferred inline
  function (in-class body, emitted through the vftable) expands the unchanged `CCountedPointer& operator=` and reproduces retail exactly.
  The PDB module streams say the setters ARE in-class inline: Ego_r `release\ui_list.obj` lists them in the deferred inline block (72-90)
  and FableWin `debug\ui_list.obj` emits them right after CList::CList in declaration order (2-19). Method worth reusing: check
  `egor_obj_functions.tsv` / `fablewin_obj_functions.tsv` stream order to tell header-inline members from .cpp members.
- The su rows are the CList(long) TU (the ??_G 0x0053CFA6 pattern); it emits SetActionOnScrollUp, ShareData, SetActionOnScrollDown in
  retail's address order.
- RestoreState's type-7 child is UI_TYPE_MENU_ENTRY (CMenuEntry); its slot 154 is CMenuEntry::GetActions (PDB x2, 0x0053E8B0, whose landed
  self is the stand-in ?Get@T@@QAEHXZ: NAME_FIXES). State 5 = UI_STATE_LIST_ACTIVE; the 5.0f update constant is at 0x012462A8.
- SaveState: the shared STLport list + `std::reverse_iterator` (FABLE_RETAIL_ICON_REVERSE_ITERATOR_PASS29 + FABLE_RETAIL_STLP_FIND_IF_INPUT)
  reproduces retail; forward-loop spellings swap esi / edi (held/savestate/DIFF.txt); `optimize("y", off)` is not needed (/Os picks the frame)
  and would make the leaf-referenced pick-any insert 38 v 37.
- 0x00535FBE is ShareData<CListArrow> (calls ReleaseData<CListArrow> 0x00535EBB), catalogued as ShareData<CAction>: NAME_FIXES.

## Checks run (per run evidence/)
Strict grades (headers + leaf) new / HEAD, non-strict new, catalog-flag strict grade + pk (su); pk_all v HEAD; symeq (rs); relsym; vtgate;
MIVT by hand (gen/mivt.py, worktree tables v the tracker sandbox after the runs); cmpfn; ppcheck; hdrcheck2 + transitive includer preprocess
compare; census of the deleted binder (su); EXPECTED_MOVES via gen/trkruns.sh with and without the derived slot lines (identical);
land_check pre (without the git shim) PASS after the claim check, re-run on the final run dirs.

## Process disclosures
No git (the no-op shim only on PATH for trk.py). Wrote only under $A. Killed no process. No landing marker appeared during my compiles.
BEH35's landing marker appeared at 02:02: my first SaveState trial compile (gen/cl1.sh) waited on it and ran after it was gone; nothing
else ran during it. After that landing I re-checked: the 8 headers my runs read, my rows' reloc_bindings / self_symbols / manifest lines and
the HEAD sources (stale.sh) all equal /home/user/FableDecomp; the CActionPointer census count is still 16. land_check pre re-run on su,
rs and ss after all edits. Evidence files hold address + mnemonic only. Trial compiles for the operator= question were scratch (deleted).
