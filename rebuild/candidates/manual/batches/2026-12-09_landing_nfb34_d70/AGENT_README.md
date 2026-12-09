# run d70 (agent NFB34, 2026-12-09): 0x00C56D70 binds the SDK spelling of the datum 0x012BEEA0 (ends D-NFB31-1)

**Needs at landing:** TABLE_CHANGES (1 delete), EXPECTED_MOVES (1 line). No header, no self change, no relabel, no descriptive line,
no catalog change, no T3 pull.
**Base:** wt_BEH69 = main 1ba66c6999, no stack. Main moved by two def76 landings while this was built (evidence/BASE_CHECK.txt).

| row | self | change |
|---|---|---|
| 0x00C56D70 | `?CreateLoopingBuffer@CDSoundStreamBuffer@@UAE_NK@Z` (unchanged) | `extern const GUID SAL_EAX30_BufferProperties;` replaces the row-local `g_eaxSourcePropertySetGuid_012beea0[16]`; the row's `struct GUID` became `typedef struct _GUID {...} GUID` so the symbol mangles `U_GUID@@` |

After the run 0x012BEEA0 has one tabled spelling, `?SAL_EAX30_BufferProperties@@3U_GUID@@B` (witness 0x00C880A0; basis: the GameCODA SDK,
one source, as landed by NFB31 run eaxa). The stand-in line is deleted: its only binder was this row (grep of rebuild/src and
rebuild/tests; the row's standalone test defines the bytes itself and is unchanged).

## Not clean / inferred
- The row keeps its stand-in class `CDSoundStreamBuffer`, its descriptive self and the stand-in callee `?CreateBuffer@CDSoundStreamBuffer`
  (0x00C57140). The DS output class cut (CSalOutputDsReverb, slot 4) will touch this row again.
- The HEAD comment called the GUID DSPROPSETID_EAX20_BufferProperties; I dropped that label from the comment and kept the bytes'
  printed value. Which EAX version the property set is was not checked.
- Test unchanged (HEAD standalone test, old array name inside it): D-NFB34-1.
## Gates
evidence/GATES.txt.
