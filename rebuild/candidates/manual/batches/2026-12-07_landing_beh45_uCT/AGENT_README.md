# runs/uCT (agent BEH45, 2026-12-07): BEH44's name-fix leads -- the LeapBack / TrollSwipe ctor COMDAT copies and four made-up ??_G selves -- READY

6 rows, ACCEPT 6/6 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered standalone tests PASS, unchanged).

| address | change | grade |
|---|---|---|
| 0x00906A80 | port + respell `??0CCreatureAction_LeapBack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` (made-up pointer form, row-local classes) -> `??0CCreatureAction_LeapBack@@QAE@AAVCThingCreatureBase@@0@Z` (FableWin 0x02B3EB50, one PDB, used as proven) on engine/CCreatureAction_LeapBack.h NEW declaration-only `_CTOR` (the VIRTUAL_MODEL class), defined out of line with the `_INLINE_CTOR` body | RELOCATION_MATCH PASS |
| 0x009081F0 | the same for TrollSwipe: -> `??0CCreatureAction_TrollSwipe@@QAE@AAVCThingCreatureBase@@0@Z` (FableWin 0x02B41080, one PDB) on CCreatureAction_TrollSwipe.h NEW `_CTOR`. 58 bytes | RELOCATION_MATCH PASS |
| 0x006F7FD0 / 0x006F8030 / 0x006F7FB0 / 0x009084F0 | port + respell the free stand-ins `?CCreatureAction_<X>_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_<X>@@HI@Z` -> `??_GCCreatureAction_<X>@@UAEPAXI@Z` (LeapBack / InterruptableMidAttack / TrollSwipe FableWin, CombatBoast Ego_d carved: one PDB each) in the landed 0x006F8010 CombatIdle form: an unnamed-namespace helper `new`s the class through the header's BEH44 `_INLINE_CTOR`, so the vtable and its ??_G are emitted | RELOCATION_MATCH PASS x4 |

- Both ctor rows call `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` 0x00857F30 (Ego_r + FableWin; bound, witness
  0x00906380). Their old callee was 0x00857F30's own (pointer-form) self spelling, not a binder line, so no table line loses a witness. No binder
  line names any old self spelling: no TABLE_CHANGES. No T3 line names a run row.
- Gates: pk_all NEQ=0 x6; vtgate2 GATE2 OK 6/6 against HEAD (every emitted 81-slot action vtable OK; slot 0 ??_G bytes EQ); relocation symbols
  logs/relocs.txt (only the unlanded ??_7 and operator delete to review); wsweep nothing missing; hdrcheck2 both CHANGED, default and every macro
  `=same`; includer proof 14/14 SAME; land_check pre (no-claim) PASS.
- Evidence: evidence/retail_<addr>.dis (address + mnemonic) for all 6.
- EXPECTED_MOVES: 0x006F7FB0 / 0x006F7FD0 / 0x006F8030 / 0x009084F0 rtti_identified -> agree_pdb; 0x00906A80 / 0x009081F0 agree_unverified -> agree_pdb.
- The unnamed-namespace helpers `Emit<X>DeletingDestructor` are internal (no retail address, NOADDR), as in the landed 0x006F8010.
- Held from this run: 0x0097CF90 VillagerAttackKnockdown ctor (EQ 94/94 on uK3's `_CTOR`, but its emitted vtable reads BAD at slot 11 Clone 0x0097D1C0
  and slot 29 IsBlockable 0x0097D0E0, both made-up selves; IsBlockable ports EQ (T3 nf319 / nf322 / nF325 "port"), Clone needs a header layout
  change: the implicit copy ctor copies the header's `_pad_0x115[3]` member, retail copies only Blockable). HELD.tsv.
