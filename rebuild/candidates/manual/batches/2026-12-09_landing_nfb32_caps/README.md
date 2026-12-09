# Landing nfb32_caps (2026-12-09, account A, agent NFB32)

One self-only row: 0x00C56060 `?SetDefaultSpeakerConfig@CAudioContext@@UAEXXZ` -> `?SetCaps@CSalOpenAL@@UAEXXZ` (slot 3 of vftable
0x012B8C18; basis `one-source:gamecoda-sdk`: the SDK 2.10 COMDAT, 48 / 48 bytes, 0 structural, 0 layout-only differences).
- The row now writes six fields of `?g_SalCaps@@3U_CCAPS@@A` (0x0139C988, already tabled) through engine/CodaCaps.h: the SDK COMDAT's six
  relocations go to that one symbol at the displacements retail uses.
- Table: 3 deletes (`g_speakerWord_0139c994`, `_0139c9ac`, `_0139ca00`, witnessed by this row only). Tracker: the three interior addresses
  leave the stand-in class. No header change.
- Flag F-NFB32-2: other landed rows still bind interior addresses of g_SalCaps under their own spellings (0x0139CA04, 0x0139CA08 and five
  more spellings of 0x0139C988); not touched here.
- Tracker gate: it printed FAIL because the expected-moves file spelt the end state `-` and the tracker prints `None` for an address that leaves it; the three observed moves (0139c994, 0139c9ac, 0139ca00: standin -> gone) are exactly the three expected. No other move.
