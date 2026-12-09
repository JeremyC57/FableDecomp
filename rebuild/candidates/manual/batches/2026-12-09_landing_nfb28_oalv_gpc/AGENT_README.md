# run oalv_gpc (agent NFB28, 2026-12-09): slot 13 of ??_7CSalOpenALVoice, ?GetPlayCursor@CSalOpenALVoice (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1. No header, table, catalog or T3 change. Independent of the other NFB28 runs.
Base: wt_BEH69 = main at e7eb469b38 (nfb27_oal landed: the opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C71E00 | `?Get@T@@QAEHXZ` -> `?GetPlayCursor@CSalOpenALVoice@@UBEIXZ` | on engine/CSalOpenALVoice.h: `unsigned int CSalOpenALVoice::GetPlayCursor() const { return 0; }` |

Evidence (verified): SDK 2.10 SalOpenALVoice.obj `?GetPlayCursor@CSalOpenALVoice@@UBEIXZ` is a 3-byte COMDAT byte-identical to retail
(evidence/SDKCMP_slots.txt); the only retail references to 0x00C71E00 are slot 13 of the three OpenAL voice vftables (0x012BEE40,
0x012B8CC8, 0x012B8D48), between ReleaseEnvelopes (slot 12) and SetPlayCursor (slot 14) as in the SDK table. Basis one-source:gamecoda-sdk.
No table line names `?Get@T@@QAEHXZ` at this address and no landed row calls it (virtual only): nothing to delete.

Limit: a 3-byte `xor eax,eax ; ret` identifies nothing by itself; the name rests on the slot position plus the SDK's identical body.
The other open slots of 0x012BEE40 (1 / 2 / 8 / 9 / 11 / 14) are not in this run: agent HELD.tsv and stage/README.md step 1.
Gates: evidence/GATES.txt.
