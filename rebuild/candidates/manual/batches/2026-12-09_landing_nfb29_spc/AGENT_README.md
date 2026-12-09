# run spc (agent NFB29, 2026-12-09): slot 14 of ??_7CSalOpenALVoice, ?SetPlayCursor@CSalOpenALVoice (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (replaces the style line of 0x00C72800, descriptive_names.tsv line 903, by address),
self_symbols line replaced by the lander. No header, reloc_bindings, catalog or T3 change. Independent of every other run.
Base: wt_BEH69 = main at 0f5fed3ff6.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72800 | `?Rewind@CAudioSource@@UAEXJ@Z` -> `?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z` | self onto engine/CSalOpenALVoice.h (m_uiVoice); the row-local voice model (CCodaVoice / CAudioSound / CAudioSource) is gone; parameter `long keepState` -> `unsigned int nCursor` |

Callee spellings unchanged: the row-local CAudioContext model of the platform object (g_AudioContext 0x0143BDB0, inline GetSourcei /
SourceRewind resolvers, `?GetProcAddress@CAudioContext`, `?SourcePlay@CAudioContext@@QAEXK@Z` 0x00C575F0) is kept verbatim from the landed
row. It ends with the CSalOpenAL platform class cut (F-NFB28-1), not here.

Evidence (verified): SDK 2.10 SalOpenALVoice.obj `?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z` has retail's instruction sequence (179 bytes both,
58 / 58 instructions, 0 structural differences, 3 layout-only differences: the m_uiVoice displacement 0x50 v 0x58; evidence/SDKCMP.txt).
Retail references to 0x00C72800 are slot 14 of the three OpenAL voice vftables, the SetPlayCursor slot of the SDK table. Basis
one-source:gamecoda-sdk (R-NFB23-1). The old self is named by self_symbols.tsv (its own line) and descriptive_names.tsv only; no
reloc_bindings line and no landed caller (virtual only): nothing to delete, so no census.

Closing proof: the cut is the row alone; the landed vftable emitter 0x00C72600 already names the new symbol undefined
(evidence/EMITTER_00c72600_nm.txt). EXPECTED_MOVES is empty: the tracker reads agree_descriptive before and after.
Inferred, not proven: the name (one source, the SDK). Gates: evidence/GATES.txt.

Slot proof (added after the first hand-back message): evidence/EMITTER_VFTABLE_SLOTS.txt. The three landed vftable emitters (0x00C72600,
0x00C56860, 0x00C56CD0) were recompiled from HEAD; in each table the relocation in this row's slot names the new symbol and the retail entry
of that slot is this row.
