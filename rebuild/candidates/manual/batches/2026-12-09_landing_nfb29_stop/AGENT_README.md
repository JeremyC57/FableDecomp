# run stop (agent NFB29, 2026-12-09): slot 11 of ??_7CSalOpenALVoice, ?Stop@CSalOpenALVoice (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (new line; the address has none today). No header, table, catalog or T3 change.
Independent of every other run. Base: wt_BEH69 = main at 0f5fed3ff6.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C727B0 | `?SetPositionB@CAudioSource@@UAE_NKK@Z` -> `?Stop@CSalOpenALVoice@@UAE_N_J@Z` | self onto engine/CSalOpenALVoice.h (m_ffParams, m_rtStop, m_uiVoice); the row-local voice model (CCodaVoice / CAudioSource, bit-field structs) is gone |

Callee spelling unchanged: `?SourcePause@CAudioContext@@QAEXK@Z` (0x00C72560) on `g_AudioContext` (0x0143BDB0), through a two-line row-local
model of the platform object. That stand-in ends with the CSalOpenAL platform class cut (F-NFB28-1), not here.

Evidence (verified): SDK 2.10 SalOpenALVoice.obj `?Stop@CSalOpenALVoice@@UAE_N_J@Z` has retail's instruction sequence (65 bytes both, 20 / 20
instructions, 0 structural differences, 1 layout-only difference: the m_uiVoice displacement 0x50 v 0x58; evidence/SDKCMP.txt). Retail
references to 0x00C727B0 are slot 11 of the three OpenAL voice vftables, the Stop slot of the SDK table. Basis one-source:gamecoda-sdk
(R-NFB23-1). No table line names the old self at this address (reloc_bindings and self_symbols grepped by symbol and by address), and no
landed row calls it (virtual only): nothing to delete, so no census.

Closing proof: the cut is the row alone. The landed vftable emitters (0x00C72600, 0x00C56860, 0x00C56CD0) already define
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES, so their objects already name this symbol in slot 11; this run gives it its address.
Inferred, not proven: the name itself (one source, the SDK). Gates: evidence/GATES.txt.
