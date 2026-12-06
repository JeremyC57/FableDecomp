# runs/removefrominterface (agent DEF, 2026-12-06, round six): 0x00A0D2D0 respelt to CAInputProcess::RemoveFromInterface (queue land1123nf295) + the nf303 census of 0x00A0D3D0 (T3 line 532)

land_scripted run dir, 4 rows, ONE unit (UNITS.tsv). Rebased on worktree 478e3f6186 (orig/ and head/payload.json fresh; the two round-five rows
are unchanged).

**T3 line 532 (nf303, 0x00A0D3D0 port (census)) is satisfied by this run.** Census entry 51 re-derived from the table at 478e3f6186
(evidence/census_objects.txt): of its 13 stand-in lines, 10 are gone and 3 remain, each binding 0x00A0D3D0. The run deletes all three, so
0x00A0D3D0 keeps exactly one spelling, `??1CAInputProcess@@UAE@XZ` (witness 0x0048D390):
- `??1CHitParametersBase_00a0d3d0@@QAE@XZ` (witness 0x0048CEC0, STANDIN): the binder row is re-authored (below) and now calls
  `??1CAInputProcess@@UAE@XZ`.
- `?scalar_destructor@CInputProcessHeroAbilitiesScreen@@QAEXXZ` (0x0048B560) and `?scalar_destructor@CInputProcessInventoryMagicScreen@@QAEXXZ`
  (0x0048B600), WRONGCLASS: stale lines. Both landed thin rows (the 0x00488D10 TU, unchanged) already reference `??1CAInputProcess@@UAE@XZ`
  (their graded objects at 478e3f6186, both RELOCATION_MATCH PASS strict); no landed source emits either old spelling. Delete only.
- **0x0048CEC0 is not CHitParameters' destructor.** It destroys members at +0x38 / +0x30 / +0x28 and tail-jumps to ~CAInputProcess: that is
  Ego_r.pdb CInputProcessZTarget (PCreature CIntelligentPointer +0x28, PHeroCombatDef CDefPointer +0x30, PTarget CIntelligentPointer
  +0x38; 64 bytes), and its one caller is ??_GCInputProcessZTarget 0x0048CEA0 (RTTI vftable slot 0). FableWin.pdb has
  `??1CInputProcessZTarget@@UAE@XZ` (player.obj, the CPlayer TU). The real `??1CHitParameters@@QAE@XZ` is 0x00789358 (table line, witness
  0x007E2600), so HEAD gave that PDB name to two addresses. Both 0x0048CEC0 and 0x0048CEA0 are re-authored as thin rows of the
  0x00488D10 CPlayer::InitInterfaces TU (the 0x0048B560 pattern): that TU constructs CInputProcessZTarget and already emits both as
  pick-any COMDATs (sel 2; checked in the 0x0048B560 object). Table: add `??1CInputProcessZTarget@@UAE@XZ 0048cec0` (witness 0x0048CEA0).
  0x0048CEA0's test prints the catalog PassPattern `CLandscapeBackgroundPatch_0048cea0_TEST PASS` (a stale prefix in the catalog; vland
  matches on it, so it is kept); relabel.tsv respells both catalog names.

Round five's text, still true:
- **0x00A0D2D0:** HEAD defined `?RemoveFromInterface@CAInputProcess_Methods@@QAEXXZ` on a local alias with a made-up slot-3 name. The
  row is re-authored on the real class of engine/CAInputProcess.h (FABLE_RETAIL_INPUTPROCESS + _ADDTOINTERFACE + _INIT +
  FABLE_RETAIL_INPUTPROCESS_VTABLE for the slot-3 Cleanup + the landed _REMOVEFROMINTERFACE declaration) and engine/CInputProcessManager.h
  (the landed friend opt-in: the protected by-reference RemoveInputProcess), as the landed AddToInterface 0x00A0D2B0. No header edit.
- **0x00A0D3D0 (~CAInputProcess, self unchanged):** HEAD's object defines a STRONG (COMDAT sel 1) same-TU copy of
  `?RemoveFromInterface@CAInputProcess@@QAEXXZ` (evidence/definers.txt). Beside the respelt 0x00A0D2D0 (sel 1) that is a second strong
  definer (LNK2005; definer link "0 new duplicates"). The row is re-authored on the same header opt-ins with RemoveFromInterface
  defined `inline`: the copy becomes pick-any (sel 2) and reads EQ at 0x00A0D2D0 (pk); ??_G stays pick-any EQ at 0x00A0D410. This also
  ports the row off its row-local 4-slot model (strict HEADER_POLICY -> RELOCATION_MATCH PASS). 0x00A0D3D0 is in T3_PORT_QUEUE (nf303,
  "port (census)"): see T3_PULL.tsv. The inline-only variant (HEAD's local model + `inline`) also matched non-strict; kept in
  runwork, not handed back.
- **Table:** six adds witnessed by 0x00A0D3D0: the ported object emits the retail 9-slot ??_7CAInputProcess@@6B@ copy (HEAD's local model
  emitted 4 slots), and slots 2 / 3 / 5 / 6 / 7 / 8 (Init 0x00486360, Cleanup 0x00486370, PreparePrimitivesForEngine 0x00486380, Update
  0x00486390, ProcessWhilePaused 0x004863F0, IsInputEventToBeSentToThisInputProcess 0x00A0D400) had no line; each landed self at those
  addresses defines exactly that symbol (self_symbols MATCH); slots 0 (??_E 0x00A0D410), 1 (AddToInterface 0x00A0D2B0) and 4 (__purecall)
  were bound already. apply_table --dry on the repo root: 0 misses, 0 new multi-target (evidence/apply_table_dry.txt). Plus one delete, the stand-in `?RemoveInputProcess@CInputProcessManagerCalls@@QAEXPAVCAInputProcess@@@Z` 0x00A0D780 (witness
  0x00A0D2D0, the only emitter). The PDB callee line (witness 0x00A0D3D0) is reproduced by both new objects.
- **Binders:** the CPlayer::UninitMode<X> rows (table witness 0x00633420) already bind the new spelling.
- **Tests:** tests/00a0d2d0_test.cpp (behaviour test, Cleanup at slot 3); 0x00A0D3D0's test unchanged.
- **Catalog:** 0x00A0D2D0 / 0x00A0D3D0 unchanged; 0x0048CEC0 / 0x0048CEA0 relabel.tsv (round six). **Tracker:** see EXPECTED_MOVES.tsv
  (round six: 0x00A0D2D0 and 0x00A0D3D0 split_fixable -> agree_pdb, 0x0048CEA0 rtti_identified -> agree_pdb).
- **Stale (by hand; land_check stops at the T3 hold before its stale stage), round six:** all eight orig/ files (four sources, four
  tests) equal the repo root after the mid-round landing (cmp); head/payload.json is a fresh recheck.py payload of the four rows at 478e3f6186.
- **Evidence (round six regrade):** evidence/pk_new_<a>.tsv, drectve_<a>.txt, definers_<a>.txt for all four rows. The 0x0048CEC0 / 0x0048CEA0
  objects are the whole 0x00488D10 TU (the object the landed 0x0048B560 / 0x0048B600 thin rows already produce), so their .drectve and
  COMDAT set are that TU's, not HEAD's row-local objects'. pk_head_* / definers.txt (round five) cover the two 0x00A0D rows.
