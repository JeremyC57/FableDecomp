# runs/vp2 (agent DEF18, 2026-12-06): 0x013B8A98 / 0x013B8AAC campaign run 2 (PRIORITY def8, + def7 for 0x0041DA2D), 6 port rows

land_scripted run dir, worktree wt_DEF18 (HEAD 1e7af89edf). **One unit (UNITS.tsv unit `vp2` for all six, so land_scripted hold_units holds them together): land all six in one commit** with the two header diffs, TABLE_CHANGES
(5 deletes), DESCRIPTIVE_NAMES (1 delete) and the derived line; the data-line delete needs every emitter moved. Headers (neither in my set nor in
BRIEF_BEH21.md's; main tree = worktree copy): engine/NUISystem_CScrollingViewport.h
(`NUISystem_CScrollingViewport_PVIEWPORTLISTENINGTOMOUSE.diff`: add-only opt-in + the size assert pinned at its old line 42) and
engine/NUISystem_CManager.h (`NUISystem_CManager_SCROLLMENU.diff`: add-only ScrollMenu declaration).

Target 0x013B8AAC: Ego_d `?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A` (protected static, one PDB set: used as proven per
the 2026-11-30 rule), through FableWin.pdb's static __fastcall accessors Get/SetPViewportListeningToMouse (inline in retail).
Emitters (c1 census + the retail operand scan c1_census/RETAIL_XREFS.tsv): sites 0x0041DA37, 0x0053E979/81, 0x0053EC50/5A/ECE2/EA, 0x0053FC59/61
lie in the six rows (0x0053FC10 / 0x0053FC20 are the dtor TU's thunks); the other sites 0x0041CAD0, 0x0053E922, 0x0053EB8A, 0x0053EB9B lie in code
with no landed row (0x0053E9A0 vfunc_1 unlanded), so no landed emitter is left on the old spelling.

| row | change | HEAD strict | new strict |
|---|---|---|---|
| 0x0053E950 ~CScrollingViewport | the opt-in define | RM PASS | RM PASS |
| 0x0053FC10 / 0x0053FC20 ??_E thunks | the same dtor TU + define | RM PASS (WARN RELOC_NAME, pre-existing) | RM PASS (same WARN) |
| 0x0053FC30 ??_G | row-local CViewport / CManager model + `new` factory -> the dtor TU over the shared header (VC7.1 emits ??_G with the dtor inlined; cmpfn 26 v 26) | HEADER_POLICY | RM PASS |
| 0x0053EBF0 ChangeState | row-local models -> NUISystem_CScrollingViewport.h + NUISystem_CManager.h (CViewport::ChangeState = CChangingStateComponent 0x0052CF40) | HEADER_POLICY | RM PASS |
| 0x0041DA2D CManager::ScrollMenu | row-local PMF-table models -> the shared NUISystem headers: CScrollBar.h CDraggable::IsDragged slot 150 via FableWin's GFDebugPDynamicCast<CComponent*,CDraggable*>, CList::GetScrollBar (+0x2BC), CComponent slot 33 = ChangeTargetPositionDelta (+0x84; the old row called it "ChangePositionDelta", the header's slot 32), CList::GPreviousSelected (1V target) through GetPreviousSelected; all virtual displacements equal retail | HEADER_POLICY | RM PASS |

- **Checks:** strict RM PASS x6; pk 0 NEQ x6 (0x0041DA2D's includes sit before its /Os + frame-pointer pragmas so the STLport iterator COMDATs
  build /O2 /Oy as retail's 0x0041C780 / 0x0041C7C0; with them after the pragmas pk showed 2 new NEQ); relsym 0 problems; vtgate 3 vftables, 154
  slots, UNBOUND=0 for each dtor-TU object; vtgate2 has no multiple-inheritance form (BAD "check by hand", as on the HEAD objects): by hand,
  the new 0x0053E950 object's ??_7 relocations equal the HEAD object's (157 lines, diff empty) and 0x0053FC30 now compiles the same source.
  hdrcheck2: both headers default and every pre-existing macro =same, only the two new macros DIFF; ppcheck rows / tests same; landed includers
  preprocessed same with and without the overlay: NUISystem_CScrollingViewport.h 5 rows, NUISystem_CManager.h 366 rows, 0 differing (the pin
  was needed: without it the 5 includers differed in the assert typedef's line number). land_check pre: claim-only FAIL, rest PASS.
- **Tables:** TABLE_CHANGES deletes `?g_pActiveScrollingViewport@NUISystem@@3PAVCScrollingViewport@1@A -> 013b8aac`, `?g_ActiveListHead@NUISystem@@3PAUComponentNode@1@A
  -> 013b8a98` (one emitter, 0x0041DA2D; it now emits the already-bound 1V GPreviousSelected) and 0x0053FC30's three made-up vftable spellings
  (6BIViewportPrimary@@@ / 6BCObserver@@@ / 6BIViewportSecondaryB@@@; sole emitter). HAND_TABLE_CHANGES.tsv deletes the 013b8aac descriptive_names line (hand step; DESCRIPTIVE_NAMES.tsv says the same).
  Derived (the lander's, kept by slotscreen): PViewportListeningToMouse -> 013b8aac (witness 0x0041DA2D).
- **EXPECTED_MOVES** (1): 0x013B8AAC agree_descriptive -> agree_pdb. 0x013B8A98 stays split_unknown (11 spellings left: runs 3-5).
- **T3:** 0x0053FC30 is listed in T3 nf480 lines 3123 / 3125 (family; made-up sub-vftable bases): it now emits the shared header's
  ??_7CScrollingViewport@NUISystem@@6BCUIInterface@1@@ / 6BCObserver@1@@ / 6BCActionParam@1@@ (as landed 0x0053E950). It does not close either line
  (family of 8 / 33 rows; land_check finds no T3 line keyed on these addresses).
Tests: host models; the made-up global names renamed (PViewportListeningToMouseModel / PreviousSelectedHeadModel); each prints its PassPattern.
- **Names:** slot 33's ChangeTargetPositionDelta is in Ego_r + FableWin (`?ChangeTargetPositionDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z`), and the shared
  header puts it at slot 33 (+0x84, retail's displacement). The other includers of NUISystem_CScrollingViewport.h (0x0041D21B CreateComponent, 0x0053F1C0
  Update) were compiled: neither emits g_pActiveScrollingViewport or the new static, so deleting the binder line strands no emitter. Follow-up: the
  header's default (#else) path still spells g_pActiveScrollingViewport; once vp2 lands nothing uses it, and a later header pass can make the
  Ego_d static the default and drop the made-up extern.
- SELF_SYMBOLS.tsv: 5 of the 6 addresses have no self_symbols line at HEAD (new lines); tracker re-measured with them applied: same 1 move.
