# runs/uSG5 (agent BEH48, 2026-12-07): two CCombatSequence `??_G` rows with the made-up vftable slots they need -- READY (independent)

4 rows, ACCEPT 4/4 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x008B4820 | @CCombatSequence_VillagerComboUnblockable_GetName@12 (made-up extern "C" __fastcall) | ?GetName@CCombatSequence_VillagerComboUnblockable@@UBE?AVCCharString@@XZ | Ego_r 0x008ECE90 + FableWin 0x02A34ED0 | RELOCATION_MATCH PASS (new standalone test, registered pass line GETNAME_VILLAGER_OK) |
| 0x00906FE0 | _CCombatSequence_KingScorpionTailPlunge_OnCreate (made-up extern "C" forwarder) | ?OnCreate@CCombatSequence_KingScorpionTailPlunge@@UAEXXZ | Ego_r 0x0092DA50 + FableWin 0x02B40ED0 | RELOCATION_MATCH PASS (HEAD test) |
| 0x008B4860 | ?ScalarDeletingDestructor@CCombatSequence_VillagerComboUnblockable@@QAEPAXI@Z | ??_GCCombatSequence_VillagerComboUnblockable@@UAEPAXI@Z | one PDB (see row) | RELOCATION_MATCH PASS |
| 0x008B3FB0 | ?ScalarDeletingDestructor@CCombatSequence_KingScorpionTailPlunge@@QAEPAXI@Z | ??_GCCombatSequence_KingScorpionTailPlunge@@UAEPAXI@Z | one PDB (see row) | RELOCATION_MATCH PASS |

- The two `??_G` rows use the uSG form (sequence header `_INLINE_CTOR` + unnamed-namespace helper). Their emitted vftables carry slot 2 (GetName) and
  slot 1 (OnCreate), which had made-up selves, so those two slot rows are ported in the same run onto the sequence headers' `_VIRTUAL_MODEL`.
  GetName uses the landed 0x008B3890 form; OnCreate is `CCombatSequenceBase::OnCreate();`, a 5-byte tail jump.
- vtgate2: the HEAD-bound log (logs/vtgate2.txt) shows only those two slots BAD (they want the made-up HEAD spellings). With the run's SELF_SYMBOLS as
  VTG_EXTRA (logs/vtgate2_extra.txt), GATE2 is OK 4/4.
- TABLE_CHANGES (1 delete): `?ctor@CCharString@@QAEXPBDH@Z` -> 0x0099EBF0, a made-up member emitted only by 008b4820 (source grep). The CCharString ctor is
  bound as ??0CCharString@@QAE@PBDJ@Z. wsweep after the line: nothing missing.
- Headers: CCombatSequence_VillagerComboUnblockable.h and CCombatSequence_KingScorpionTailPlunge.h (`_INLINE_CTOR`, add-only). hdrcheck2 every macro `=same`;
  includer proof 9/9 SAME. pk_all NEQ=0; land_check pre (no-claim) PASS.
- EXPECTED_MOVES: the 4 addresses rtti_identified -> agree_pdb.
