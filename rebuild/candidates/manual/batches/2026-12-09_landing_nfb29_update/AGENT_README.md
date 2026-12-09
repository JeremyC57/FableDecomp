# run update (agent NFB29, 2026-12-09): slot 9 of ??_7CSalOpenALVoice, ?Update@CSalOpenALVoice (1 row)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (replaces the style line of 0x00C73050, descriptive_names.tsv line 910, by address),
self_symbols line replaced by the lander. No header, reloc_bindings, catalog (flags stay `/d2inlT145`) or T3 change. Independent of every
other run. Base: wt_BEH69 = main at 0f5fed3ff6.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C73050 | `?UpdateStream@CAudioSource@@UAEJPAVCAudioObject@@_J@Z` -> `?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` | self onto engine/CSalOpenALVoice.h (m_pcBuffer, m_rtStop, m_ffParams, m_uiVoice, m_nQueued; virtual `Stop(0)` in place of the stand-in `SetPositionB(0, 0)`); the row-local voice class is gone; its inline `IsPlaying` member became a file-level inline |

Callee spellings unchanged. The platform object keeps its stand-in CAudioContext model (F-NFB28-1). The two non-virtual members of this
voice class at 0x00C72E00 / 0x00C72C40 keep `?ApplySound@CAudioSource` / `?QueueNextBuffer@CAudioSource` through a row-local binder
struct, as in run pq (D-NFB29-1). The source and its queue keep the landed row-local layouts (CAudioObject / CircularQueue), because
they are the stand-in parameter types of those two callees; that goes with D-NFB29-1 too.

**Correction of NFB28's notes (F-NFB29-1):** this body IS the SDK's. SDK 2.10 SalOpenALVoice.obj
`?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` is 672 bytes, retail is 672 bytes, 225 / 225 instructions, 0 structural differences,
9 layout-only differences (m_uiVoice 0x50 v 0x58, m_nQueued 0x58 v 0x60, the Stop slot 0x4C v 0x2C); evidence/SDKCMP.txt. NFB28's
"672 v 729 bytes, 22 structural" was the compare tool reading past the row's end: no int3 padding separates it from 0x00C732F0, so the
next function's 22 instructions were counted (tools/sdkcmp2.py now takes RLEN=<catalog length>). So the basis is
one-source:gamecoda-sdk (R-NFB23-1), not slot-position. Create and Release were re-checked: padding follows both, their figures stand.

Lead for later cuts (not used in this run's tables): because the sequence is the SDK's, the SDK relocations name the callees at each
site (evidence/SDK_RELOCS.txt): 0x00C72E00 = `?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z`, 0x00C72C40 =
`?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z`, 0x00C575F0 = `?SourcePlay@CSalOpenAL@@QAEXI@Z`, 0x00C72560 =
`?SourcePause@CSalOpenAL@@QAEXI@Z`, 0x00C4D740 = `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z`, 0x0143BDB0 = `?g_OpenAL@@3VCSalOpenAL@@A`.
These are call-site inferences from one source; the callee bodies were not compared here.

The old self is named only by its own self_symbols / descriptive_names lines; no reloc_bindings line targets 0x00C73050 and no landed
row calls it (virtual only): nothing to delete, so no census. Closing proof: the cut is the row alone; the landed vftable emitter
0x00C72600 already names the new symbol undefined (evidence/EMITTER_00c72600_nm.txt). EXPECTED_MOVES is empty: agree_descriptive before
and after. Inferred, not proven: the name (one source, the SDK). Gates: evidence/GATES.txt.

Slot proof (added after the first hand-back message): evidence/EMITTER_VFTABLE_SLOTS.txt. The three landed vftable emitters (0x00C72600,
0x00C56860, 0x00C56CD0) were recompiled from HEAD; in each table the relocation in this row's slot names the new symbol and the retail entry
of that slot is this row.
