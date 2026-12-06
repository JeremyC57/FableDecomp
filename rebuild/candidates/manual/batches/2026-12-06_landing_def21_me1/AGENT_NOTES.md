# Agent DEF21 (2026-12-06): the def lane after DEF20 (worktree wt_DEF21, HEAD 6f1b1ad560)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/me1 | 0x0042A1B6 respell (DEBT.tsv: one pre-existing NEQ copy, 0x0053B321's): junk BuildTreeArray -> STLport map<unsigned long, CUIState> `_M_erase` (/Os owner; cc ruling step 1) | **READY** |
| runs/me2 | (DEBT.tsv: one pre-existing NEQ copy, 0x00535AB0 / 0x00535AC0's map()) 0x0042ABE1 clear, 0x0042B755 ~_Rb_tree, 0x0042BF35 map() respells (same /Os owner family); TABLE_CHANGES 2 deletes + 1 add | **READY** |
| runs/cc | DEF20's 0x00532D90 / 0x005334A0 / 0x00533720 unit, re-measured with the four-part record + DEBT.tsv (11 lines) | **READY after me1 + me2** (ruling's recipe met; see runs/cc/README.md) |
| runs/fc | 0x0052F140 FakeChildDying (slot 89), 0x0052E710 ChangeState (48), 0x0052E840 ProcessChangeState (58) respells | **READY** (independent) |
| runs/tp | 0x0052EEC0 GetTargetRelativeRenderPosition ported onto NUISystem_CComponent.h (QBE -> UBE, slot 122) | **READY** (independent) |
| not attempted | 0x00531BA0 / 0x00531EC0 slot conflicts; DEF19 held list rows 0x00530F30 / 0x00531000 / 0x0054E980; 0x0043F230; 0x0067CF40 binder; campaign run 3; Ego_d default path in NUISystem_CScrollingViewport.h; 0x0062A180 | context (see Follow-ups) |

## Landing order
1. runs/me1 (TABLE_CHANGES: 1 delete). 2. runs/me2 (TABLE_CHANGES: 2 deletes + 1 add, all witnessed in the run). 3. runs/cc (DEF20's
TABLE_CHANGES 3 deletes; apply HAND_TABLE_CHANGES 7 adds after the land; DEBT.tsv lines). 4. runs/fc and runs/tp any time (independent of each other and of 1-3).
EXPECTED_MOVES were measured cumulatively in that order (tracker sandbox with each run's relabel.tsv applied to the catalog copy,
SELF_SYMBOLS, TABLE_CHANGES and HAND lines: gen/mkafter.py + gen/trk.py + gen/moves.py): me1 none; me2 0x0042ABE1 -> agree_std,
0x0042BF35 -> agree_pdb; cc 0x0042A1B6 -> agree_std, 0x0052F340 new -> agree_pdb; fc three agree_unverified -> agree_pdb; tp 0x0052EEC0 agree_unverified -> agree_pdb.
No derived slot lines: me1 / me2 / fc emit no vtable; cc's slot lines are DEF20's HAND lines (witness 0x00532D90).

## T3 lines ported
None (land_check holds stage: no T3 line, live lock or open claim names any row of the four runs).

## Headers
No header changed by me1 / me2 / fc / tp (tp defines two existing opt-ins, FABLE_RETAIL_C2DVECTOR and FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR). runs/cc carries DEF20's engine/NUISystem_CComponent.h (my set; not in BRIEF_BEH25.md's set);
hdrcheck2 re-run: default=same and every pre-existing macro =same; the repo's copy is unchanged since DEF20, so DEF20's 736-includer
preprocess compare carries (runs/cc/evidence/ppinc_DEF20.txt).

## What DEF21 learned
- **DEF20's "4 new to the build" was wrong.** The landed /Os 0x0041E6D3 (CManager::Action) already defines all four map<unsigned long,
  CUIState> COMDATs (_M_erase, clear, ~_Rb_tree, map()) and 0x0053CB9B three, symeq-identical to retail's /Os bodies; DEF20's census
  of 25 objects did not include them. Confirmed with catalog flags (recheck.py + vland --recheck-landed over 296 landed rows that can
  instantiate the map: runs/me1/evidence/CENSUS.tsv): definers 0x0041E6D3 (all five EQ), 0x0053CB9B (three EQ), 0x0053B321 (_M_erase
  48-byte NEQ, frame kept by optimize("y", off); clear / ~_Rb_tree EQ), 0x00535AB0 / 0x00535AC0 (map() 54-byte /O2 NEQ). Both NEQs are
  already NEQ with HEAD's tables (pre-existing, not leaf-called; me1 / me2 DEBT.tsv). A definer census must include the landed callers
  that bind the symbol (reloc_bindings target column) and every row whose headers can instantiate it.
- **Link-order evidence needs /opt:noref.** link.exe /dll /noentry without it drops every unreferenced COMDAT (empty t.dll). With
  /opt:noref /opt:noicf /map and explicit object order, t.map names the kept definer; gen/kept.py disassembles it. The reversed
  order is the control (it must keep the other copy, or the test proves nothing).
- **pk_all reads FABLE_ROOT (default /home/user/FableDecomp, the repo HEAD), not the worktree.** For a post-land pk, point FABLE_ROOT at
  a sandbox root whose oracles carry the earlier runs' tables (trk/<n>/sbx from gen/trk.py does).
- A binder add that types a gained COMDAT (here `_Rb_tree(comp, alloc)` -> 0x0042B72B) makes an already-present /O2 copy measurable: cc's
  ctors go from 9 to 11 NEQ; it is a DEBT line, not a new defect.
- A by-value virtual whose result is consumed from the returned pointer (`fadd [eax]`, one call for X and Y) is `v += call()` with
  C2DVector::operator+= (FABLE_RETAIL_C2DVECTOR); a named copy or a const reference keeps a second stack slot.
- Tiny virtual bodies (`ret` / `ret 4`): check every reference in rtti-vtables-full.tsv before respelling (identical-code folding); the
  three fc rows are each referenced at one slot only.

## Follow-ups (not attempted)
- 0x00531BA0 AddPositionChild (QAE -> UAE, slot 124), 0x00531EC0 Update (QAE binder -> UAE, slot 1).
- 0x0042B72B: NAME_FIXES (STLport _Rb_tree ctor); respelling it needs a binder for 0x0042AC52 (`_Rb_tree_base(const allocator&)`, junk
  self `?Allocator_Alloc_56bytes@@YIPAPAXPAPAXPAXPBX@Z`).
- 0x0042B755 stays split_unknown until 0x0053CB7F's junk binder `?AutoTinyScalarDestructor_0042b755@@YIXPAX@Z` is respelt.

## Process
No git (a no-op shim on PATH for naming_status); wrote only under $A; every compile / grade / land_check waited on LANDING_IN_PROGRESS
(BEH25 landed during the session; mkrun waited it out). Exceptions, all read-only and run while no landing was in progress: hdrcheck2,
the direct pk_all / symeq / vtgate2 / mivt calls, trk.py (naming_status in a sandbox) and the census analysis did not loop on the
lock. Background jobs were my own (waits, land_check, census builds); nothing killed.
