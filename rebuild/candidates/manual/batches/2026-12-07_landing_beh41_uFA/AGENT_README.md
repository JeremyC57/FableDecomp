# runs/uFA (agent BEH41, 2026-12-07): five 0x00859A20 made-up binder emitters (two FinishAction shapes) -- READY

| address | change | grade |
|---|---|---|
| 0x008B69D0 | port + respell `?FinishAction@CCreatureAction_UnsheatheWeapons_Methods@@UAEXXZ` (made-up `_Methods` wrapper, free stand-in callees) -> `?FinishAction@CCreatureAction_UnsheatheWeapons@@UAEXXZ` (Ego_r + FableWin) on engine/CCreatureAction_UnsheatheWeapons.h VIRTUAL_MODEL | RELOCATION_MATCH PASS strict, first attempt |
| 0x008B93B0 | port + respell `?CCreatureAction_ForcePushOutOf_FinishAction@@YIXPAVCCreatureAction_ForcePushOutOf@@@Z` (free __fastcall stand-in, row-local vtable model) -> `?FinishAction@CCreatureAction_ForcePushOutOf@@UAEXXZ` (Ego_r + FableWin) on engine/CCreatureAction_ForcePushOutOf.h VIRTUAL_MODEL; new standalone model test (HEAD's linked the free stand-in), same pass line `FORCEPUSH_FINISH_OK` | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CABE0 | port + respell `?FinishAction@CCreatureAction_SummonerLightningOrbInto@@QAEXXZ` (public non-virtual on a row-local CCreatureAction_Base model) -> `?FinishAction@CCreatureAction_SummonerLightningOrbInto@@UAEXXZ` (Ego_r + FableWin) on engine/CCreatureAction_SummonerLightningOrbInto.h CLASS + add-only `_FINISHACTION` | RELOCATION_MATCH PASS strict, first attempt |
| 0x00865E20 | port + respell: HEAD Leaf `?FinishAction@CCreatureAction_Die@@UAEXXZ` named another function (CCreatureAction_Die's is Ego_r 0x00847930) over row-local RetObj / SubObj / `Base` models -> `?FinishAction@CCombatAction_GenericResponseToDecapitation@@UAEXXZ` (retail vftable 0x0125AD94 slot 4, its only reference; Ego_r 0x0083BB50 + FableWin 0x0281E160; header VIRTUAL_MODEL slot 4) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008C3F00 | the byte twin, same wrong Leaf -> `?FinishAction@CCreatureAction_ScorpionKingDeath@@UAEXXZ` (vftable 0x0126272C slot 4; Ego_r 0x008FB9E0 + FableWin 0x02A261D0; header VIRTUAL_MODEL slot 4) | RELOCATION_MATCH PASS strict, first attempt |

- Body of the first three (byte-identical 27 bytes): `if (!HasPerformedAction()) PerformAction(); CCombatActionBase::FinishAction();` -- the landed 0x008BF500 /
  0x008B6A20 shape; callees by their bound PDB spellings `?HasPerformedAction@CCreatureActionBase@@QBE_NXZ` (witness 0x008B6A90) and the protected
  `?FinishAction@CCombatActionBase@@MAEXXZ` (witness 0x008BA140). Prelude: the landed SummonerSummonInto ctor 0x008CBCF0's lines (MELEE, FINISHACTION) plus
  CCreatureActionBase.h `_HASPERFORMEDACTION`; no ctor, so no vtable is emitted.
  The two Kill rows: `CCombatActionBase::FinishAction(); PCreature->Kill(true);` (Kill 0x004C9B80 by its self `?Kill@CThing@@QAEX_N@Z`).
- Headers: engine/CCreatureAction_SummonerLightningOrbInto.h add-only `_FINISHACTION` (the slot-4 override declaration; the CLASS-branch size assert pinned
  at its old line 25). Not in BRIEF_DEF34.md's set (NUISystem, CCountedPointer.h, CTCHeroExperience.h, CTCInGameMenu.h, *Def*.h, stlport/fable_containers.h).
  hdrcheck2 CHANGED, default and every pre-existing macro `=same`; includer proof 1 / 1 SAME (0x007175D0).
- TABLE_CHANGES: 7 deletes -- `?FinishAction_00859a20@Base@@UAEXXZ` (emitters 0x00865E20 + 0x008C3F00, both here), and -- the three made-up 0x00859A20 forms (`?UnsheatheWeapons_BaseFinishAction@@...`, `?BaseFinishAction@CCreatureAction_Base@@QAEXXZ`,
  `?CreatureAction_FinishAction_Base@@...`) and the three made-up 0x006925A0 forms (`?UnsheatheWeapons_CheckPredicate@@...`, `?Check@CCreatureAction_SummonerLightningOrbInto@@QAE_NXZ`,
  `?CreatureForcePush_Check@@...`); each line's witness is its only emitter (grep of rebuild/src + tests), now calling the bound PDB spellings. No add.
- EXPECTED_MOVES (trksim2): 0x008B69D0 / 0x008B93B0 / 0x008CABE0 rtti_identified -> agree_pdb; 0x00865E20 / 0x008C3F00 rtti_conflict -> agree_pdb. 0x00859A20 and 0x006925A0 keep their status here (other
  made-up forms remain: 0x00859A20 the public `?FinishAction@CCombatActionBase@@QAEXXZ` (witness 0x008CF610; at least ten FinishAction rows emit it, HELD); 0x006925A0 `?IsChestOpen@...` (0x00842B60)).
- Gates: pk_all NEQ=0 x5 (nothing addressed but the selves); vtgate2 GATE2 OK 5/5 (no ??_7); relocation symbols: two existing PDB lines per row;
  land_check pre (no-claim) PASS with T3PORT="008b69d0:nf319 008b69d0:nf321 008b93b0:nf324 008cabe0:nf296": nf319 / nf321 / nf324 name exactly these
  ports (`skipped-port` / `skipped-held` `?FinishAction@<class>@@UAEXXZ`; nf321's hold reason, HasPerformedAction being a T3 column-2 target, is the
  callee spelling the landed 0x008B6A20 / 0x008BF500 already use); nf296 (column 2 0x006925A0, done-partial) lists 0x008CABE0 as a left caller to respell
  to HasPerformedAction, which this run does -- set aside for pre / land; the coordinator retires the 0x008CABE0 part of nf296 and the other three
  lines after. wsweep: nothing missing. ppcheck n/a.
- Manifest names already `FinishAction` on the three classes: no relabel.
- T3 nf374 (column 2 0x00859A20, `skipped-held` binder 0x00865E20: stand-in class in the binder) is answered by this run for 0x00865E20; it does not
  key on a run row, so land_check does not hold it; the coordinator may retire that part.
- NAME_FIXES: 0x00865E20 / 0x008C3F00 wrong landed Leaf (no self_symbols line carried it).
