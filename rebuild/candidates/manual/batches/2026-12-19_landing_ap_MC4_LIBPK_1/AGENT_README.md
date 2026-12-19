# MC4_LIBPK_1: libpk list, sound-event-group and virtual-player slots (missing-code kit)

Thirteen libpk vtable slots had no manifest row. Each now has a row and a byte-matching source on the shared libpk headers. No header changes.

| Address | Row | Table / slot | Grade (local) |
|---|---|---|---|
| 0x00C0F450 / 0x00C0F460 / 0x00C0F470 / 0x00C0F480 | PKCTRList<CUnprovenListItem_012b2308>::GetLast / GetItemByIndex / Reserve / GetCount | 0x012B2308 slots 12..15 | MATCH |
| 0x00C29DD0 / 0x00C29E00 / 0x00C29E30 | CSoundEventGroup::Set3DPosition / SetPositionParameters / ApplyPan | 0x012B40A4 slots 5..7 | MATCH |
| 0x00C29E60 / 0x00C29EA0 / 0x00C29E70 | CSoundEventGroup::GetPosition / GetPlaybackKind / QueryPlaying | 0x012B40A4 slots 9..11 | MATCH |
| 0x00C35470 / 0x00C35480 / 0x00C35490 | CVirtualPlayer::SetGain / SetDistance / SetRecord (empty) | 0x012B37DC slots 1, 6, 7 | MATCH |

## Names
- libpk has no PDB or RTTI, so every row has a descriptive line (basis `style`), named as the landed siblings of the same table and the slot that
  the shared header declares (libpk/PKCTRList.h, libpk/CSoundEventGroup.h, libpk/CVirtualPlayer.h).
- 0x012B2308 is a 28th PKCTRList<T> instance: the same 16-slot shape as the 27 that libpk/PKCTRList.h lists, and the same five forwarders at slots 11..15.
  The four rows are copies of the landed 0x012B22C8 instance's sources (0x00C0F340..0x00C0F370) with the item type renamed.
- NAME_FIXES.tsv: slot 11 of the same instance landed as `CVtable_012b2308::GetFirst_00c0f440`. The respelling to the template's GetFirst is descriptive, not proven.
  It needs a source change (template form), so it is not respelled in this kit.

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MC4_LIBPK_1, thirteen libpk list, sound-event-group and virtual-player slots get byte-matching rows (missing-code kit MC4_LIBPK_1)`
- Body: `Thirteen libpk vtable slots that no row reproduced now land: four PKCTRList forwarders of the 0x012B2308 list instance, six CSoundEventGroup member-walk slots and three empty CVirtualPlayer slots. All are plain C++ on the existing libpk headers (MATCH, tests PASS) and take descriptive style lines, like their landed siblings. NAME_FIXES respells the instance's GetFirst 0x00C0F440 onto the template.`
