# runs/uGA (agent BEH49, 2026-12-07): twelve CCreatureAction `??_G` rows on the R48-3 copy-constructor form -- READY (independent)

12 rows, ACCEPT 12/12 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | class | vftable | name source | define block from |
|---|---|---|---|---|
| 0x0097D130 | CCreatureAction_VillagerAttackKnockdown | 0x01298F74 | Ego_d carved | the Clone row's |
| 0x008C0020 | CCreatureAction_GenericLeaderCommand | 0x0127F75C | FableWin 0x02A02970 | the Clone row's |
| 0x008C0040 | CCreatureAction_UnblockableMidAttack | 0x0127F8A4 | Ego_d carved | the Clone row's |
| 0x008B8760 | CCreatureAction_MidAttackSide | 0x0127AB3C | Ego_d carved | those of the shared-header ctor row 0x008B8200 |
| 0x00908570 | CCreatureAction_WalkOutOf | 0x0128EBA4 | Ego_d carved | those of the shared-header ctor row 0x009083A0 |
| 0x00908590 | CCreatureAction_WalkInto | 0x0128ECFC | FableWin 0x02B42A00 | the Clone row's |
| 0x008BDD60 | CCreatureAction_CastWillEnflameSpell | 0x0127B9DC | FableWin 0x02A170D0 | the Clone row's |
| 0x009084D0 | CCreatureAction_TrollTunnel | 0x0128E504 | Ego_r 0x008F80C0 + FableWin 0x02B41FC0 | the Clone row's |
| 0x00908510 | CCreatureAction_TrollIdle | 0x0128E79C | FableWin 0x02B43050 | those of the shared-header ctor row 0x00908270 |
| 0x0090A7C0 | CCreatureAction_MidAttack360 | 0x0128EFD4 | FableWin 0x02B44220 | those of the shared-header ctor row 0x0090A700 |
| 0x008BE070 | CCreatureAction_CastWillLightningSpell | 0x0127DB2C | FableWin 0x02A1DF30 | the Clone row's |
| 0x00908460 | CCreatureAction_TrollWhackGroundBase | 0x0128E0EC | FableWin 0x02B41640 | those of the shared-header TrollTunnel ctor row 0x00908160 |

Every row was the made-up free `?CCreatureAction_<C>_scalar_deleting_destructor@@YIPAXPAV<C>@@HI@Z` over a row-local struct; now `??_G<C>@@UAEPAXI@Z`
(one PDB set each, used as proven; TrollTunnel has two). Form (R48-3): an unnamed-namespace helper `return new C(source);` with `const C& source`, through the implicit copy
constructor FableWin lists (`??0C@@QAE@ABV0@@Z`), which the landed Clone rows expand the same way: its vtable store emits the vftable and the `??_G`, with
no inline ctor retail does not have. No header is edited. Each row includes the class's shared header with the define block of its landed Clone row, or,
where that Clone row still models the class locally (MidAttackSide, WalkOutOf, TrollIdle, MidAttack360), the block of the class's ported ctor row
(0x008B8200 / 0x009083A0 / 0x00908270 / 0x0090A700). TrollWhackGroundBase (no Clone row; its ctors are inline in retail, R48-2) takes the TrollTunnel
ctor row's block on the base class.

- 0x008BE070 (CastWillLightningSpell) is a 13th lead found in this hand-back (slot 0 of the vftable uLS's ctor emits); the TrollAngryGroundPound `??_G`
  0x00908480 is in run uTG (its vftable's slot 3 is ported there).
- pk_all NEQ=0 x12. The object also carries the implicit copy constructor as a pick-any COMDAT (no retail address: NOADDR); the HEAD Clone row 0x008C01E0 emits the same COMDAT (llvm-nm).
- vtgate2 GATE2 OK 12/12 against HEAD bindings (no made-up slot self besides slot 0). Relocation symbols: the base destructor, ??3, ??_7 only.
- land_check pre (no-claim) PASS; no T3 line names these rows. No table line binds the old made-up selves. Callers: vftable slot 0 only.
- EXPECTED_MOVES: the 12 rows rtti_identified -> agree_pdb.
