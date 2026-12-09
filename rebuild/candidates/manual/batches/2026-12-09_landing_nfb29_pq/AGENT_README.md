# run pq (agent NFB29, 2026-12-09): slot 8 of ??_7CSalOpenALVoice, ?PlayQueue@CSalOpenALVoice (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (replaces the style line of 0x00C72FE0, descriptive_names.tsv line 909, by address),
self_symbols line replaced by the lander. No header, reloc_bindings, catalog or T3 change. Independent of every other run.
Base: wt_BEH69 = main at 0f5fed3ff6.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72FE0 | `?Update@CAudioSource@@UAEJPAVCAudioObject@@_J@Z` -> `?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` | self onto engine/CSalOpenALVoice.h; the source's queue through engine/CCodaSource.h `Queue()` instead of the row-local CAudioObject / CircularQueue layouts |

Callee spellings unchanged, and this is the debt the run leaves (D-NFB29-1): the two non-virtual members of this same voice class,
`?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z` (0x00C72E00) and `?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z`
(0x00C72C40), are still landed under stand-in spellings, so the row calls them through a row-local binder struct `CAudioSource`
(two declarations, `reinterpret_cast` of `this`). The SDK body calls CSalOpenALVoice::CalcParams and ::UpdateQueue at these two points;
whether 0x00C72E00 / 0x00C72C40 are those members is not shown here (their bodies were not SDK-compared in this run). Their respell
would be a cut of {0x00C72E00, 0x00C72C40, this row, 0x00C73050 (the other caller of 0x00C72E00)} plus ApplySound's six stand-in callees.
`?InitQueue@CSalBaseVoice` (0x00C59BC0) and virtual InitPlay are already on their real names.

Evidence (verified): SDK 2.10 SalOpenALVoice.obj `?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` has retail's instruction sequence
(108 bytes both, 50 / 50 instructions, 0 structural differences, 1 layout-only difference: the InitPlay vftable displacement 0x64 v 0x44;
evidence/SDKCMP.txt). Retail references to 0x00C72FE0 are slot 8 of the three OpenAL voice vftables, the PlayQueue slot of the SDK table.
Basis one-source:gamecoda-sdk (R-NFB23-1). The old self is named by self_symbols.tsv (its own line) and descriptive_names.tsv only; no
reloc_bindings line targets 0x00C72FE0 and no landed row calls it (virtual only): nothing to delete, so no census.

Closing proof: the cut is the row alone; the landed vftable emitter 0x00C72600 already names the new symbol undefined
(evidence/EMITTER_00c72600_nm.txt). EXPECTED_MOVES is empty: the tracker reads agree_descriptive before and after.
Inferred, not proven: the name (one source, the SDK). Gates: evidence/GATES.txt.

Slot proof (added after the first hand-back message): evidence/EMITTER_VFTABLE_SLOTS.txt. The three landed vftable emitters (0x00C72600,
0x00C56860, 0x00C56CD0) were recompiled from HEAD; in each table the relocation in this row's slot names the new symbol and the retail entry
of that slot is this row.
