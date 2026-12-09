# run ool3 (agent NFB31, 2026-12-09): the three out-of-line copies of the SDK source inlines onto ?...@CSalOpenAL (3 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; against main af5aa756af: 10 lines added, 0 removed or changed; one new
default-off macro `FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE`), relabel 3, DESCRIPTIVE_NAMES 3 (each replaces the row's `style` line),
self_symbols by the lander (0x00C575A0 and 0x00C725B0 have no line today; 0x00C576E0's is replaced). TABLE_CHANGES, HAND_TABLE_CHANGES,
CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty. **Base:** wt_BEH69 = main af5aa756af, nothing stacked.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C575A0 | `?GetSourcei@CAudioContext@@QAEXKJPAJ@Z` -> `?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z` | self onto engine/CSalOpenAL.h (m_pGetSourceI +0x68 through GetALProcAddress) |
| 0x00C725B0 | `?SourceRewind@CAudioContext@@QAEXK@Z` -> `?SourceRewind@CSalOpenAL@@QAEXI@Z` | the same (m_pSourceRewind +0x84) |
| 0x00C576E0 | `?SourceUnqueueBuffers@CAudioContext@@QAEXKJPAK@Z` -> `?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z` | the same (m_pSourceUnqueueBuffers +0x90); the old row's address-helper emission and named `void* proc` are gone |

This ends debt D-NFB30-3 for these three addresses: the header inlines NFB30 run play added under the SDK names now have their retail
out-of-line copies under the same names (one name per address). 0x00C57550 (`?Sourcei@CAudioContext`, B's inline SourceI) is not in this
run: it has two callers (0x00C57800, B's unmatched 0x00C72D00).

## Why the run is closed with three self rows
None of the three has a retail caller or any absolute reference (evidence/CALLERS.txt): the callers expand the header inline. No
reloc_bindings line names the stand-in spellings (evidence/CENSUS.txt), so there is no table delete and no witness to move. Each row's
only relocations are the string, ?ALGetProcAddress@CSalOpenAL 0x00C4D740 (B's spelling, already bound; the stand-in
?GetProcAddress@CAudioContext keeps its witness 0x00C558A0) and the GetProcAddress import.

## Names (one source: inferred, not proven)
All three are `one-source:gamecoda-sdk`: SDK 2.10 SalOpenALVoice.obj emits each as an inline COMDAT with retail's instruction sequence
over the row length (evidence/SDKCMP.txt: 0 structural, 1 layout-only each). The body compare cannot tell SDK siblings of one shape
apart (GetSourceI v SourceI / SourceF / SourceFv; SourceRewind v DistanceModel / GetString; SourceUnqueueBuffers v SourceQueueBuffers):
the discriminator is the string each row pushes and the slot it caches into ("alGetSourcei" 0x012B8E64 -> +0x68, "alSourceRewind"
0x012BEE30 -> +0x84, "alSourceUnqueueBuffers" 0x012B8EAC -> +0x90), stated in each DESCRIPTIVE_NAMES line. No PDB set names them.

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B)
`FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE` (needs FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES): GetSourceI / SourceRewind /
SourceUnqueueBuffers become declarations instead of the inline bodies, for the rows that define the out-of-line copies. The three inline
bodies of run play are wrapped in `#ifdef ... #else ... #endif`, not changed. No macro is retired. Proof: logs/ppid.txt (24 includers
`same`), evidence/B_ROWS_REGRADE.txt (21 of 21 landed row includers PASS ns and strict, in a sandbox root, no overlay).

## Landing caution
As in runs pause / play (RN-NFB30-1): the rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h; a direct include of an
overlay copy makes cl spin.

## Not clean / inferred
- One-source names (the SDK). Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.
- Whether retail declared these three with `unsigned int` / `int` (SDK) rather than the old `unsigned long` / `long` is taken from the
  SDK symbols; the bytes do not tell.

## Gates
evidence/GATES.txt.
