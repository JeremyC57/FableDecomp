# runs/uGD (agent BEH47, 2026-12-07): three `??_G` rows whose vtables uON2 now emits -- READY (lands with or after uON2)

3 rows, ACCEPT 3/3 strict headers + strict leaf (RELOCATION_MATCH + HEAD's registered tests PASS; the tests are standalone and keep their PassPatterns).

| address | was (made-up free self) | now (FableWin.pdb, one PDB) | grade |
|---|---|---|---|
| 0x00906F20 | ?CCreatureAction_BanditKingBackOff_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingBackOff@@HI@Z | ??_GCCreatureAction_BanditKingBackOff@@UAEPAXI@Z (0x02B3FD50) | RELOCATION_MATCH PASS |
| 0x00906F00 | ?CCreatureAction_BanditKingAdvance_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingAdvance@@HI@Z | ??_GCCreatureAction_BanditKingAdvance@@UAEPAXI@Z (0x02B3FFD0) | RELOCATION_MATCH PASS |
| 0x008AE260 | ?CCreatureAction_ForcePushInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ForcePushInto@@HI@Z | ??_GCCreatureAction_ForcePushInto@@UAEPAXI@Z (0x02AAB070) | RELOCATION_MATCH PASS |

- The BEH45 uCT / BEH46 uOC2 form: an unnamed-namespace helper builds the class through the uON2 `_INLINE_CTOR`, so the TU emits the vtable and the `??_G`
  (the helper is internal, no address). The implicit derived destructor expands to the bare `??1CCombatActionBase@@UAE@XZ` call (bound, 0x0062E900), as retail.
- HEADERS/ = uON2's three headers, byte-identical (no further change); hdrcheck2 2 CHANGED `=same` + 1 NEW, includer proof 6/6 SAME.
- No table line names these selves (no caller; vftable slot 0 only), so no TABLE_CHANGES. vtgate2 GATE2 OK 3/3 (81 slots each); pk_all NEQ=0;
  land_check pre (no-claim) PASS. These were the three slot-0 `??_E` CONFLICT cases the uON2 vtables would add to slotscreen; after uGD the derived
  `??_E` lines see PDB `??_G` selves.
- EXPECTED_MOVES: the 3 addresses rtti_identified -> agree_pdb.
