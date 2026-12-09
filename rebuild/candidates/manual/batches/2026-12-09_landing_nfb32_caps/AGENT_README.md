# run caps (agent NFB32, 2026-12-09): slot 3 of the OpenAL platform onto ?SetCaps@CSalOpenAL (1 row, self-only)

**Needs at landing:** TABLE_CHANGES (3 deletes), relabel 1, DESCRIPTIVE_NAMES 1 (replaces the row's `style` line), EXPECTED_MOVES
(3 data addresses standin -> -), self_symbols by the lander. No header change. HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL empty.
**Base:** wt_BEH69 = main 314484b834, no stack; independent of runs stop and gpa.

| row | self (old -> new) | body |
|---|---|---|
| 0x00C56060 | `?SetDefaultSpeakerConfig@CAudioContext@@UAEXXZ` -> `?SetCaps@CSalOpenAL@@UAEXXZ` | six stores into `g_SalCaps` (engine/CodaCaps.h `_CCAPS`): HW2DVoice.ffFormats = HW3DVoice.ffFormats = 3, ffOutputConfig = 0, nSpeakers = 2, ffSpeakers = 0, nHWReverbs = 1 |

## The six globals (F-NFB31-6, done)
The SDK COMDAT's six relocations all go to `?g_SalCaps@@3U_CCAPS@@A` at the same displacements retail uses from 0x0139C988, which
landed rows already bind as g_SalCaps. So the six address-named globals of the HEAD row were fields of that record. Three had table
lines witnessed by this row only (`?g_speakerWord_0139c994 / _0139c9ac / _0139ca00@@3JA`): deleted. The field names are those of
B's / the SDK's `_CCAPS` layout in engine/CodaCaps.h (SDK CodeView layout per that header; I did not re-derive it).

## Name (one source: inferred, not proven)
`one-source:gamecoda-sdk`: SDK COMDAT 48 / 48 bytes, 9 / 9 instructions, 0 structural, 0 layout-only, relocations as above; slot 3 of
retail vftable 0x012B8C18 = slot 3 of the SDK `??_7CSalOpenAL@@6B@`.

## Not clean / inferred
- Other landed rows bind interior addresses of the record under their own spellings (`?g_speakerCount@@3JA` 0x0139CA04,
  `?g_speakerMask@@3KA` 0x0139CA08, witness 0x00C448D0, and five more spellings of 0x0139C988 itself): not this run's rows
  (F-NFB32-2).
- Test is the HEAD standalone test, unchanged, PASS; it still spells its local model.

## Gates
evidence/GATES.txt.
