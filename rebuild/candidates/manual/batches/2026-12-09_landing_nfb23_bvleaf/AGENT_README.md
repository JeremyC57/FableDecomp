# run bvleaf (agent NFB23, 2026-12-09): SalSw wave step 05 -- two CSalBaseVoice leaf slots onto their SDK selves (PlayBuffer, EAXGet)

HAND_TABLE_CHANGES is empty. TABLE_CHANGES has one add (an in-run witness line the derive asked for). No T3 line is set aside. Independent
of every other NFB23 run.

2 rows, both ACCEPT; no header change (existing opt-ins only, so no HEADERS/ and no ppid); tests unchanged. Base: wt_BEH69 = main at
473921bdeb; orig/ and head/payload.json equal it.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C59720 | `?Play@CCodaVoice@@UAEJPAVCAudioObject@@@Z` | `?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z` | MATCH PASS / PASS |
| 0x00C59820 | `?GetEAXProperty@CCodaVoice@@UAEJPBXKPAXK@Z` | `?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z` | RELOCATION_MATCH PASS / PASS |

- **Names and SDK body comparison (evidence/SDKCMP.txt):**
  - PlayBuffer: SalBaseVoice.obj defines it; same 74 bytes / 29 instructions, 3 vtable-displacement differences. Basis
    `one-source:gamecoda-sdk`.
  - EAXGet: the SDK declares and defines the symbol, but its body is the 8-byte stub `mov eax,-9 ; ret 10h`; retail's 55 bytes forward to
    the EAX object as the landed native EAXSet (0x00C597E0, slot 15) does. The name rests on slot 16 (the slot after EAXSet in all five
    voice vtables), so the basis is `slot-position (SDK 2.10 fork; body differs)` (R-NFB18-1 / R-NFB22-1).
  - Both lines REPLACE style lines.
- **Sources:** 0x00C59720 on engine/CSalBaseVoice.h + engine/CCodaSource.h (inline GetBuffer / IsLooping / GetSourcePlayCursor reproduce
  retail's shape; no view of the source). 0x00C59820 on engine/CSalBaseVoice.h; its callee 0x00C4E380 and the global 0x0143BB70 keep the
  spellings bound today (`?GetVoiceProperty@CEAXManager@@...`, the callee's landed self, and `?g_pEAXManager@@3PAVCEAXManager@@A`) through
  row-local views. The landed EAXSet spells its own callee on engine/CCodaEAX.h; moving 0x00C4E380 there is that row's cut (F-NFB23-2).
- **Cut (R-NFB4-2):** neither address has a code reference or a binding as a target (x/refgraph.tsv at 473921bdeb); only vtable slots.
- **Tables:** SELF_SYMBOLS 2 (both inserts: neither address had a self_symbols line); relabel 2; TABLE_CHANGES 1 add
  `?GetVoiceProperty@CEAXManager@@QAEJKPAXKPAUCEAXVoice@@@Z 00c4e380` witness 00c59820: a gap that predates the run (HEAD emits the same
  symbol, the table had no line; relsym at $W reports it as its one problem, evidence/RELSYM.txt), which the witness derive asks for. With
  the add: derive 0 missing, control 1 of 1.
- **EXPECTED_MOVES:** none (both stay agree_descriptive).
- **Gates (evidence/):** grades head / new / after, ns + strict (STANDIN_LEAF = the catalog label, fixed by relabel); pk against main 0 NEQ;
  witness and tracker rerun with the add; purity genuine; passchk unchanged tests; land_check pre stops at the claim stage only, lcrest PASS.
