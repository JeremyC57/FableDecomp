# run create (agent NFB29, 2026-12-09): slot 1 of ??_7CSalOpenALVoice, `?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (replaces the style line of 0x00C72930, descriptive_names.tsv line 904, by address),
self_symbols line set by the lander. No header, reloc_bindings, catalog or T3 change. Independent of every other run.
Base: wt_BEH69 = main at 0f5fed3ff6.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72930 | `?Initialise@CAudioSource@@UAEJPAVCAudioObject@@@Z` -> `?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` | self onto engine/CSalOpenALVoice.h (m_uiVoice); the row-local voice class is gone |

Callee spellings unchanged: the row-local CAudioContext model of the platform object (g_AudioContext 0x0143BDB0, its inline resolvers,
`?GetProcAddress@CAudioContext`, `?CheckError@CAudioContext`) is kept verbatim from the landed row; it ends with the CSalOpenAL platform
class cut (F-NFB28-1), not here. The direct base call stays `?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z` (0x00C596E0).

Evidence (verified): retail references to 0x00C72930 are slot 1 of the three OpenAL voice vftables (0x012BEE40, 0x012B8CC8, 0x012B8D48). The
landed vftable emitter 0x00C72600 (??_7CSalOpenALVoice, on the fork's slot order) already names `?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` undefined in that slot
(evidence/EMITTER_00c72600_nm.txt): the header's override set fixes the name once the class is CSalOpenALVoice. SDK 2.10
SalOpenALVoice.obj defines the same symbol, but its body is **not** retail's (154 v 259 bytes, 48 v 79 instructions, 41 structural differences; evidence/SDKCMP.txt), so the basis is
`slot-position (SDK 2.10 fork; body differs)` (R-NFB26-1), not one-source:gamecoda-sdk. The old self is named only by its own
self_symbols / descriptive_names lines; no reloc_bindings line targets 0x00C72930 and no landed row calls it (virtual only): nothing to
delete, so no census.

EXPECTED_MOVES is empty: the tracker reads agree_descriptive before and after. Inferred, not proven: the name (slot position in a
table whose class is itself SDK-named). Gates: evidence/GATES.txt.

Slot proof (added after the first hand-back message): evidence/EMITTER_VFTABLE_SLOTS.txt. The three landed vftable emitters (0x00C72600,
0x00C56860, 0x00C56CD0) were recompiled from HEAD; in each table the relocation in this row's slot names the new symbol and the retail entry
of that slot is this row.
