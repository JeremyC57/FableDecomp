# HP12 slot notes

No `_VIRTUALS` list was added or changed this pass (no header edit).

- **CGameScriptThing (0x012852CC):** 5 more override selves land on HP11's list (slots 17 MsgIsTriggeredBy 0x008D0C50, 18 MsgIsKilledBy
  0x008D04E0, 20 MsgIsUsedBy 0x008D0E00, 37 MsgPerformedSpecialAbility 0x008D2610, 63 IsBeingCarriedBy 0x008D0730). With HP11's 30 that is
  35 of the 38 short addresses; slots 28 / 30 / 33 (0x008D1B80 / 0x008D1DD0 / 0x008D21B0) are held (HOLDS.tsv). The implicit-dtor
  definer 0x008D4740 still does not define `_VIRTUALS` (needs every override self landed).
- **CEngineLandscapeRenderer (0x012A2B54):** slot 4 0x00B6B0B0 now carries ?Render@CEngineLandscapeRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
  (UNITS/hp12_celr_render); slot 11 0x00B676A0 was already agree_pdb (?OnReleaseDefaultPoolResources@CEngineLandscapeRenderer@@UAEXXZ,
  RELOCATION_MATCH PASS at HEAD; no self_symbols.tsv line). So the definers 0x00B67920 / 0x00B69000 can take
  FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS next pass (HP11 measured: no code byte changes, the table turns all-retail); that needs
  the RHP10-7 `??_7` HEAD v new proof with a planted control, not run here.
