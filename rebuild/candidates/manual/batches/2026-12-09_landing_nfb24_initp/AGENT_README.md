# run initp (agent NFB24, 2026-12-09): SalSw wave -- the InitParams cut (CSalSwBaseVoice::InitParams with its 3D / 2D overrides)

Stacks on nothing (base wt_BEH69 = main at d6fee8e495). HAND_TABLE_CHANGES is empty. No T3 line is set aside. Header opt-ins in two
headers (ppid in logs/ppid.txt). No test changes (the three tests are self-contained models; PassPatterns unchanged).

3 rows, all ACCEPT; orig/ and head/payload.json equal d6fee8e495.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5BD00 | `?SetParameters@CSoftwareVoice@@UAEKPAVCCodaBuffer@@PBUSVoiceDesc@@@Z` | `?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C551D0 | `?Start@CAudioSource@@QAEKPAUCSoundDesc@@PAUCPlayParams@@@Z` | `?InitParams@CSalSw3DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` | RELOCATION_MATCH PASS / PASS (same) |
| 0x00C5C2D0 | `?SetParameters@CSoftwareStreamVoice@@UAEKPAVCCodaBuffer@@PBUSVoiceDesc@@@Z` | `?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` | RELOCATION_MATCH PASS / PASS (same) |

- **Names and SDK body comparison (evidence/SDKCMP.txt, tools/sdkcmp2.py):** all three are SDK 2.10 CODAApi.lib Release symbols with the
  SDK instruction sequence and no structural difference. 0x00C5BD00: 69 / 69 instructions, 203 v SDK 200 bytes (one disp8 -> disp32,
  R-NFB23-1), 7 displacement / branch-offset differences. 0x00C551D0: same 153 bytes / 47 instructions, 8 displacement-only.
  0x00C5C2D0: same 140 bytes / 50 instructions, 3 displacement-only. All `one-source:gamecoda-sdk`.
- **Header opt-ins (add-only):**
  - engine/CSalSw2DVoice.h: `FABLE_RETAIL_CSALSW2D_INITPARAMS` declares the protected virtual override `InitParams` (no new slot; 8 added lines).
  - engine/CSalIIRFilter.h: `FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR` makes `Clear()` the in-class inline `{ m_iZ = 0; }` (the 3D
    InitParams expands it twice; default branch keeps the declaration byte-for-byte).
  - 0x00C551D0's override declaration is the existing `FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES`.
  - ppid against d6fee8e495: 42 landed includers of the two headers the same, 0 DIFF; controls 00c551d0 / 00c5c2d0 DIFF (00c5bd00
    includes neither header: control same); 0 landed files define either macro.
- **Sources:** all three stand-in models are gone (this clears F-NFB22-1 / F-NFB23-3 for 0x00C5BD00 and 0x00C5C2D0: no `extern
  g_mixRing`, no SetCapacity / SizeRing declarations).
  - 0x00C5BD00 calls 0x00C59C20 / 0x00C59FC0 through a row-local view on their landed stand-in selves `?StartEnvelope@CCodaVoice@@...`
    / `?StartVibrato@CCodaVoice@@...` (D-NFB24-1: they are the SDK's InitLevelEnvelope / InitPitchLFO, masked bytes identical; their
    respell is its own cut, F-NFB24-1). TimeToFrames and UpdateMultiFuncLFO come from the header.
  - 0x00C5C2D0: `pcSource->Get2D()->Get2DParams()` (both header inlines) gives retail's `neg al ; sbb ; not ; and ; add 0FCh`.
  - 0x00C551D0: the lone `pcSource->Is3D();` statement reproduces the unused virtual call both retail and the SDK body keep.
- **Cut (R-NFB4-2):** 0x00C5BD00 has two call sites (0x00C551E9, 0x00C5C2FA), both rows of this run, and two bindings (witnesses 00c551d0,
  00c5c2d0). 0x00C551D0 and 0x00C5C2D0 have no code reference and no binding as a target (vtable data references 0x012B8B38 /
  0x012B5DC8 only; the vftable emitters still spell stand-ins, the held ctor unit). x/refgraph.tsv regenerated at d6fee8e495.
- **Tables:** SELF_SYMBOLS 3; relabel 3; TABLE_CHANGES 3 deletes + 1 add: delete `?Configure@CAudioSource@@... 00c5bd00` (00c551d0),
  delete `?SetParameters@CSoftwareVoice@@... 00c5bd00` (00c5c2d0), add `?InitParams@CSalSwBaseVoice@@... 00c5bd00` (00c551d0), delete
  `?SetModulation@CCodaVoice@@QAEXPBUSModulationParams@@@Z 00c5a9d0` (00c5bd00; the address keeps its self spelling, witness 00c5acb0).
- **DESCRIPTIVE_NAMES:** 4 lines. 00c551d0 and 00c5c2d0 REPLACE their style lines; 00c5bd00 is new; 00c5a9d0 is new and not a row
  (R-NFB23-2: the run leaves it with one bound name).
- **EXPECTED_MOVES:** 00c5bd00 split_unknown -> agree_descriptive; 00c5a9d0 split_unknown -> agree_descriptive. 00c551d0 / 00c5c2d0 stay
  agree_descriptive (style line -> one-source line).
- **Gates (evidence/):** grades head / new / after, ns + strict; relsym 0 problems; pk against main 0 NEQ (NOADDR only: header
  inlines GetCaps, Clear, Get2D, Get2DParams, IsStereoFilter); witness control 3 of 3 reproduced, derive 0 missing; purity genuine;
  passchk OK; land_check pre stops at the claim stage only, lcrest PASS. The after-sandbox STANDIN_LEAF warnings are the catalog
  label only (relabel.tsv carries the new class / name).
