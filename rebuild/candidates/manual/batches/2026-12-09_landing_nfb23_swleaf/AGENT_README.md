# run swleaf (agent NFB23, 2026-12-09): SalSw wave step 04 -- three CSalSwBaseVoice leaf slots onto their SDK selves (Mix, StartRunOut, PlayQueue)

HAND_TABLE_CHANGES is empty. TABLE_CHANGES has one delete. No T3 line is set aside. Independent of every other NFB23 run.

3 rows, all ACCEPT; no header change (existing opt-ins only, so no HEADERS/ and no ppid); tests unchanged. Base: wt_BEH69 = main at 473921bdeb;
orig/ and head/payload.json equal it.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5B0F0 | `?RenderBlock@CSoftwareVoice@@UAEXPAVCAudioRingBuffer@@K_N@Z` | `?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C5A6B0 | `?StoreConstant_00c5a6b0@CClass_00c5a6b0@@QAEXJJ@Z` | `?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z` | MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C5B250 | `?StartSound@CSoftwareVoice@@UAEJPAVCAudioObject@@_J@Z` | `?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z` | RELOCATION_MATCH PASS / PASS |

- **Names and SDK body comparison (evidence/SDKCMP.txt, instruction-level, tools/sdkcmp2.py):** all three are defined by the SDK object
  SalSwBaseVoice.obj and sit at the slots the SDK class order predicts (24, 27, 8).
  - StartRunOut: same 13 bytes but the member displacement. PlayQueue: same 162 bytes / 63 instructions, 3 displacement differences.
  - Mix: the same 48 instructions, but the SDK COMDAT is 119 bytes and retail 116: the two virtual calls are disp8 in the 28-slot native
    vtable and disp32 in the SDK, which also shifts the loop-alignment padding. I kept `one-source:gamecoda-sdk` and say so in the note;
    it is not "same length", so the coordinator may prefer another basis wording (the instruction sequence does not differ).
  - DESCRIPTIVE_NAMES: 4 lines. Mix and PlayQueue REPLACE style lines; StartRunOut is new (the address had none); the fourth is a NEW
    line for 0x00C5ACB0 `?CalcParams@CSalSwBaseVoice@@AAEXPBVCCodaSource@@_J@Z` (not a row of this run: see Tables), with its body
    comparison (240 / 240 instructions, no structural difference, 34 displacement differences, 653 v 662 bytes).
- **Sources:** all three on engine/CSalSwBaseVoice.h with the opt-ins the landed 0x00C5A2A0 uses. Callees that are not in the cut keep
  the spellings bound today, through row-local views: Mix's platform global `?g_pCodaSystem@@3PAUCCodaSystem@@A` (0x0143BC2C, eleven
  spellings, not this run's), PlayQueue's `?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z` (0x00C59BC0 = the SDK's
  CSalBaseVoice::InitQueue, F-NFB23-1). PlayQueue's clock global is now the bound `?g_AudioClockRate@@3_JA` (HEAD emitted the unbound
  `?g_performanceFrequency@@3_JA`).
- **Cut (R-NFB4-2):** none of the three addresses has a code reference or a binding as a target (x/refgraph.tsv at 473921bdeb); only
  vtable slots reference them, and no landed vftable emitter binds those slots by name.
- **Tables:** SELF_SYMBOLS 3 (0x00C5B250 had no self_symbols line: insert); relabel 3; TABLE_CHANGES 1 delete:
  `?ScheduleSound@CSoftwareVoice@@QAEXPAVCAudioObject@@_J@Z 00c5acb0` (witness 00c5b250). The ported PlayQueue calls the landed self
  `?CalcParams@CSalSwBaseVoice@@AAEXPBVCCodaSource@@_J@Z`, whose pair is already bound (witness B's 00c5b7c0, untouched), so there is no
  add. This closes the brief's "0x00C5ACB0: two names" item: the address has one name after this run.
- **EXPECTED_MOVES:** 00c5a6b0 standin -> agree_descriptive; 00c5acb0 split_unknown -> agree_descriptive (00c5b0f0 / 00c5b250 stay
  agree_descriptive).
- **Gates (evidence/):** grades head / new / after, ns + strict (the STANDIN_LEAF warning is the catalog label, fixed by relabel, as in
  NFB22's runs); relsym 0 problems; pk against main 0 NEQ (NOADDR inline accessors only); witness control 1 of 1, derive 0 missing;
  tracker moves as above; purity genuine; passchk unchanged tests; land_check pre stops at the claim stage only, lcrest PASS.
