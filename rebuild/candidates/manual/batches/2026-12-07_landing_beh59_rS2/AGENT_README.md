# BEH59 run rS2 (land_scripted): two CAIStateGroup slot-11 rows moved off made-up stand-in classes onto their shared headers' VIRTUAL_MODEL (unblocks nS2)
| address | old self (made-up) | new self (Ego_r + FableWin) | retail references |
|---|---|---|---|
| 0x0092BCB0 | ?IsRunnable@CAvoidStateView@@QAE_NXZ | ?IsRunnable@CAIStateGroup_AvoidRegionExit@@UAE_NXZ | 1 vftable dword (AvoidRegionExit 0x0128AFC0 slot 11) |
| 0x00954CD0 | ?IsRunnable@CAIStateGroupMazeTutorialBattleUseShieldMethods@@QAE_NXZ | ?IsRunnable@CAIStateGroup_MazeTutorialBattleUseShield@@UAE_NXZ | 1 vftable dword (UseShield 0x0128C350 slot 11) |
- Change: each row drops its row-local flat CAIStateGroupBase view and stand-in class and defines the PDB member on the shared header's existing VIRTUAL_MODEL opt-in
  (engine/CAIStateGroup_AvoidRegionExit.h; engine/CAIStateGroup_MazeTutorialBattleUseShield.h over CAIStateGroup_MazeBase.h) over the polymorphic retail
  CAIStateGroupBase (GetWorld from its GOTOBED_WORLD declaration). AvoidRegionExit's Position is the header's Position_X/Y/Z, assigned as one C3DVector; UseShield's three
  getters stay as a row-local forceinline view (no symbol). Both objects are instruction- and relocation-identical to HEAD's but for the self (fdiff 0 lines). No header edit.
- Census: the old spellings are only in self_symbols.tsv and the rows themselves. TABLE_CHANGES: none. T3: no line names either row.
- The row-local view's inline getters are emitted as unreferenced pick-any COMDATs under the view's name (no address; pk NOADDR notes), exactly as HEAD emitted
  them under the _Methods name (FABLE_FORCEINLINE does not stop VC7.1 emitting them; tried, reverted).
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS 2 / 2. Strict headers: HEADER_POLICY on both, as HEAD (one SHARED_HEADER warning fewer).
- pk_all: one NEQ each, identical at HEAD (land_check's pk_head: ?GetPItem@?$CIntelligentPointer@VCThingAICreature@@@@QBE... 0x00A01B50 in 0x0092BCB0,
  ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCWhisperBattleDef@@@@@Z 0x00956590 in 0x00954CD0): HEAD debt, not new. vtgate2: GATE2 OK.
- Tracker: 2 moves rtti_identified -> agree_pdb. Witness (with nS2, logs/sim_S2): 4 / 4 RELOCATION_MATCH, 0 rows miss a pair, control 2 / 2 reproduced.
- land_check pre: the no-claim copy PASSES every stage (logs/land_check_pre_noclaim.log); the stock one stops at the claim line.
