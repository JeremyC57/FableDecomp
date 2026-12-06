# Agent DEF25 (2026-12-06): the def lane after DEF24 (worktree wt_DEF25, HEAD 13f2ab7337)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/rm | scope 1: 0x0067CE50 COpinionReactionManagerDef::operator= fully onto engine/COpinionReactionManagerDef.h (compiler-generated assignment, the 0x004F914A / 0x00631720 form), + the three stand-in tree operator= rows it calls respelt to STLport (0x0067D030 / 0x0067D190 / 0x0067D2F0, NF64 form of 0x004E99AE); 11 TABLE_CHANGES deletes (incl. the 0x0067CF40 `??4CReactionMatchList` binder); relabel x3; one unit | **READY** (strict RM PASS x4, pk 0 NEQ, relsym 0 after the run's own selfs) |
| runs/sl | scope 2: 0x00555CF0 CScrollableList::ProcessEvent ported onto the shared headers (0x00549440 TU form), self `UAEXH` -> `UAEXW4EEvent@2@@Z`; the made-up `Observer` base binder of 0x0052E830 and two more made-up binders deleted; 2 add-only header opt-ins | **READY** (strict RM PASS; pk: the same 3 NEQ pick-any COMDATs as HEAD's object, identical: RN564-2) |
| held/00531ba0 | scope 4: AddPositionChild, two more honest attempts (DEF23's v7 re-run: one fxch; v9: explicit sum over a const-ref temporary, reads [esp] not [eax]) | **HELD** (HELD.tsv; HEADER_REQUESTS line 1: C2DVector.h is in no agent set) |
| held | scope 3 (0x013B8A98 campaign runs 3-5: run 3's g_ListRegistry pair is a 4-row cascade), 0x0062A180 and the CWorld rows, 0x00556540 | HELD.tsv (not attempted: context) |

## Landing order
rm, then sl. Independent (no shared row, header or table line). EXPECTED_MOVES measured cumulatively in that order with gen/trkruns.sh
(tables incl. relabel / SELF_SYMBOLS / TABLE_CHANGES and the run sources swapped in): rm 8 moves (0x0067CF40 / 0x0067D450 split_fixable ->
agree_pdb; 0x0067D030 / 190 / 2F0 standin -> agree_std; 0x0067D0F0 / 250 / 3B0 split_unknown -> agree_std); sl 2 moves (0x00555CF0
agree_unverified -> agree_pdb, 0x0040A740 split_fixable -> agree_pdb). rm re-measured with its 5 derived witness lines added: identical
(runs/rm/evidence/MOVES_with_derived.txt). sl has no derived line (every callee spelling already bound).

## Main check
Measured at 13f2ab7337. After the landing that ran during this hand-back, against /home/user/FableDecomp (no git): every orig/
source and test of rm / sl equals main's copy, both NUISystem header bases equal main's, ppcheck `same` x10, and all 14 TABLE_CHANGES delete
lines are present on main's reloc_bindings.tsv with the same witness. No ruling needed (RULINGS_NEEDED.tsv is header-only).

## T3 lines ported
None (land_check pre stops only at the claim line for rm / sl; land_check_rest: no T3 line, live lock or open claim; PASS after the claim
check).

## Headers
Both are NUISystem headers (my set since DEF22); neither is in BRIEF_BEH30.md's set. Add-only opt-ins, runs/sl/HEADERS (+ unified diffs):
- engine/NUISystem_CScrollableList.h FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT: `virtual void ProcessEvent(EEvent);` (Ego_r + FableWin). Its
  size assert moved, so it is pinned (`FABLE_STATIC_ASSERT_AT(38, ...)`).
- engine/NUISystem_CRedefinerList.h FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES: `static bool __fastcall CanAcceptChanges();` (Ego_r +
  FableWin; 0x00556540).
hdrcheck2: default=same and every pre-existing macro =same for both; 14 + 8 landed includers (src + tests) preprocess identically.

## Findings
- **A full port can expose stand-in callee selves.** 0x0067CE50 on the shared header calls each map's tree operator= by its STLport
  spelling; three of those rows were still `CRetailTree_*` stand-ins (no Leaf line), so relsym shows 3 UNDEF until they are respelt in the
  same unit. The NF64 explicit instantiation (FABLE_RETAIL_STLP_TREE_ASSIGN_BODY) gives the /O2 inline-clear body too (75 / 75), with no
  pragma: the tree rows' TU is /O2 where 0x004E99AE's is /Os.
- **CObserver-side overrides port with the CTextSlider TU form**: the `lea ecx,[esi-4]` member calls, the `neg / sbb / and` CObserver* cast
  for RemoveObserver and the out-of-line list<CList*> calls all come from the shared headers.
- **0x013B8A98 run 3 (`g_ListRegistry`) is a cascade**: 0x00536A30 / 0x0053B7F0 call std::find 0x0053C8D0 and list erase 0x0053C7B9, whose
  own selves are made-up (`??0CVector_0053c8d0`, `std_list_node_unlink`). 0x0053C8D0 is a /Gr __fastcall find (ecx = result, edx = &value,
  the iterators on the stack, `ret 8`) that calls __find(.., input_iterator_tag) 0x00535F38; the port needs a /Gr TU form and both callee
  respells in one unit (NAME_FIXES).
- 0x013B8AC4 has three made-up emitter spellings (g_obj, g_redefinerMgr, s_pActiveList) for Ego_d's protected static
  ?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A (NAME_FIXES).
- **0x00531BA0's last sum** needs a member operator+ on the ConvertVector temporary (this = eax) that adds Y first (this.Y + v.Y) and then
  v.X + this.X with no hoisted copy; ADD_COPY_RHS_X hoists v.X (the fxch), a const-ref explicit sum reads the temporary from the stack.
- **gen/pkcmp.sh's HEAD pk is NOOBJ for a row whose strict HEAD grade is HEADER_POLICY** (no object): it read sl's HEAD as NEQ=0 and its
  three NEQ as new-only. Compile orig/ directly (cl1.sh) for HEAD's pk in that case.
- tracker: a run without rows/ makes trkruns.sh's `find -name "*_*.cpp"` match every source (argument list too long); give a table-only
  measurement run a copy of the base run's rows.

## Process disclosures
- No git (the shim was on PATH only for naming_status via trk.py; land_check ran with the real git). Every grade / compile / land_check
  waited on LANDING_IN_PROGRESS. Wrote only under $A. Killed no process.
- A temporary measurement run dir runs/_drm (rm + the derived add lines) was created and deleted after measuring.
