# T1B6 held rows (2026-12-08): b1 0x0062A180, b3 0x00DC0FF0 (both matched)

## Rulings (coordinator)
- **b1, 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (MATCH, EQ 1492, /GS):** held for one address, one name. Its object calls
  0x00581D8E as `?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ` (const: Ego_r + FableWin + Ego_d, and
  engine/CTCInventory.h:96), but the landed 0x00581D8E self is `...@@QAE_NXZ`. Landing b1 now would put a second name on 0x00581D8E. Agent
  NFB9 runs `inv581` (port 0x00581D8E onto the header); b1 lands right after it with b1/TABLE_CHANGES.tsv (13 adds: the six ctors, the six
  dtors now landed by p62a180, and the QBE line). Its six RELOC_NAME warnings were the dtor labels p62a180 fixed.
- **b3, 0x00DC0FF0 CQ_OakValeBanditRaidScript::WatchForLevelChanges (MATCH, EQ 1915), R6-1:** 5 cut-scene COMDAT copies differ from
  retail (MovieBase dtor, ReleaseData, the pair dtor, _M_erase, clear; b3/pk_00dc0ff0.tsv). Under EXTRA_RULES 2026-11-24 a new row lands with
  such copies only when each is proven object-identical to a landed HEAD copy (symeq: bytes, relocation symbols, COMDAT selection), no fix is
  on record, nothing else is NEQ, and it is booked. "Landed precedents emit them too" is not that proof. Next agent: symeq each of the five
  against the landed emitters (0x00D321C0 / 0x00D32630 / 0x00D6D670 / 0x00D8BCD0 / 0x00D647F0), as T1B5 did for 0x00D32630; then book the
  T3 emitter lines.

**b1 superseded 2026-12-08:** landed as `batches/2026-12-08_landing_t1b6_b1` after NFB9 run inv581 respelt 0x00581D8E to QBE. b3 stays held here (agent T1B7 is on its proof).

**b3 superseded 2026-12-08:** agent T1B7 proved the pick-any conditions; landed as `batches/2026-12-08_landing_t1b7_b3`. Nothing is held here now.
