# runs/uK2 (agent BEH44, 2026-12-07): CCombatSequence OnCreate pass, two-action rows -- READY

| address | change | grade |
|---|---|---|
| 0x009066C0 / 0x00909CB0 | BanditAttackMiddle / WhisperAttackCombo OnCreate (two CCreatureAction_InterruptableMidAttack) -> sequence `_VIRTUAL_MODEL`, CCombatSequenceBase.h `+ _ACCESSORS`, CCombatAction.h, CCreatureAction_InterruptableMidAttack.h `_VIRTUAL_MODEL` + NEW `_INLINE_CTOR` (priority 150, InterruptTime left unset as retail) | RELOCATION_MATCH PASS strict, first attempt |
| 0x00907750 / 0x00907840 | TrollDoubleSwipe / TrollDoubleSwipeNonMelee OnCreate (two CCreatureAction_TrollSwipe) -> CCreatureAction_TrollSwipe.h `_VIRTUAL_MODEL` + NEW `_INLINE_CTOR` | RELOCATION_MATCH PASS strict, first attempt |

- Selves unchanged; no TABLE_CHANGES; no relabel. All four use `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`.
- Headers (neither in BRIEF_DEF36.md's set): InterruptableMidAttack.h (Ego_r 0x008EB600 + FableWin 0x02A9AFF0 `(CThingCreatureBase&, CThing&)`)
  and TrollSwipe.h (FableWin 0x02B41080 only: one PDB) `_INLINE_CTOR` blocks; the asserts after them pinned (58 / 59; 33). hdrcheck2 both CHANGED,
  every macro `=same`; includer proof 16 / 16 SAME. runs/uK3 carries a byte-identical InterruptableMidAttack.h: land uK2 first.
- Gates: strict 4/4; pk_all NEQ=0 x4; vtgate2 GATE2 OK 4/4 (81-slot IMA / TrollSwipe vtables, every slot OK); relocs reviewed; wsweep nothing
  witnessed; trksim2 no move; land_check pre (no-claim) PASS.
- Leads (NAME_FIXES.tsv): 0x009081F0 TrollSwipe ctor COMDAT on a pointer-form self; ??_G selves 0x006F7FB0 (IMA) / 0x009084F0 (TrollSwipe) made-up.
