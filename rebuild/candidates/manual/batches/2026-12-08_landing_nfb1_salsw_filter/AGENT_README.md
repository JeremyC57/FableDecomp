# salsw_filter -- CSalSwFilter ProcessLP / ProcessEQ / fades + CSalSwBaseVoice::StereoFilter (item 2, part 1)

Frees 3 of B's 7 RELOC_NAME warnings on 0x00C5B7C0 (ProcessLP 0x00C6BAE0, ProcessEQ 0x00C6B9D0, StereoFilter 0x00C5AFC0). The
other three voice callees (0x00C5AF50 / 0x00C5B300 / 0x00C5B480) are HELD (root HELD.tsv, RULINGS_NEEDED R-NFB1-1), and
GetDesc 0x00C3C4A0 stays B's accepted pre-existing alias label. So 0x00C5B7C0 is not yet free.

| address | old self (descriptive) | new self (GameCODA SDK 2.10) | header |
|---|---|---|---|
| 00c6bae0 | ?Filter@CStateVariableFilter@@QAEXPAFK@Z | ?ProcessLP@CSalSwFilter@@QAEXPAFI@Z | engine/CSalSwFilter.h |
| 00c6b9d0 | ?FilterWithGain@CStateVariableFilter@@QAEXPAFK@Z | ?ProcessEQ@CSalSwFilter@@QAEXPAFI@Z | engine/CSalSwFilter.h |
| 00c6b8c0 | ?FilterRamped@CStateVariableFilter@@QAEXPAFK@Z | ?ProcessLPFade@CSalSwFilter@@AAEXPAFI@Z | engine/CSalSwFilter.h |
| 00c6b7c0 | ?FilterRampedWithGain@CStateVariableFilter@@QAEXPAFK@Z | ?ProcessEQFade@CSalSwFilter@@AAEXPAFI@Z | engine/CSalSwFilter.h |
| 00c5afc0 | ?ApplyFilter@CSoftwareVoice@@QAEXPAFKK@Z | ?StereoFilter@CSalSwBaseVoice@@AAEXPAFII@Z | engine/CSalSwBaseVoice.h |

- The fades are forced: on the shared header ProcessLP / ProcessEQ can only call the private ProcessLPFade / ProcessEQFade. Identity
  from the SDK object, not prose: CODAApi.lib Release SalSwFilter.obj, ProcessLP REL32 at +0x43 -> ?ProcessLPFade (retail call
  0x00C6BB22 = 0x00C6BAE0+0x42), ProcessEQ REL32 at +0x52 -> ?ProcessEQFade (retail 0x00C6BA21 = 0x00C6B9D0+0x51).
- Names: one source (the SDK; 0 hits for CSalSw in egor/fablewin/egod pdb names and egod_carved_names), so each takes a
  descriptive_names line, basis `one-source:gamecoda-sdk` (root DESCRIPTIVE_NAMES.tsv: 3 replace the libpk style lines, 2 new).
- Bodies: park50 research/00c5b7c0/filters (B's shared-header reconstruction), regraded here; preambles keep the landed Retail-asm
  citations (libpk/FtoL.h, grade retail_asm as before). StereoFilter: the header's inline body (FABLE_RETAIL_SAL_SW_BASE_VOICE_UPDATE_INLINES_PASS30)
  written out of line, because the SDK release object holds it in a NODUPLICATES COMDAT (selection 1), not a pick-any inline.
- Header opt-ins: existing macros only (CSalSwFilter: VOICE_PORT30 + UPDATE_PASS30; CSalSwBaseVoice: PASS22_CSALSW_CALCPARAMS +
  CSALSWBUFFER_ISEMPTY + UPDATE_PASS30). No header edit.
- Flags / toolset: unchanged (stock /O2 /Oy /W3, lane default). No Compiler marker.
- Tests: all production-linked (the self-contained link fails, the verifier then links the row object). Private members are reached by
  defining a public member as the harness (ProcessLP / ProcessEQ for the fades; SetPlayCursor, called non-virtually on raw storage,
  for StereoFilter). The 0x00C6B7C0 test now asserts retail's truncation quirk (-100 -> -99, 32767 -> 32766), which the old
  standalone model's `(long)v` hid.

## Tables
- TABLE_CHANGES.tsv: 5 deletes (reloc_bindings lines this run deletes):
  `?FilterRampedWithGain@CStateVariableFilter@@QAEXPAFK@Z 00c6b7c0 00c6b9d0`, `?FilterRamped@CStateVariableFilter@@QAEXPAFK@Z 00c6b8c0 00c6bae0`,
  `?Process@CVoiceFilter@@QAEXPAFK@Z 00c6b9d0 00c5afc0`, `?ProcessRamped@CVoiceFilter@@QAEXPAFK@Z 00c6bae0 00c5afc0`,
  `?g_mixBlockLength@@3KA 0139c9f0 00c6b8c0`. No adds: every new call resolves to a self of this run; g_SalCaps+0x68 resolves
  through the existing `?g_SalCaps@@3U_CCAPS@@A 0139c988 00c3db80`.
- relabel.tsv: 5 catalog labels (CSalSwFilter::ProcessEQFade / ProcessLPFade / ProcessEQ / ProcessLP, CSalSwBaseVoice::StereoFilter).
- EXPECTED_MOVES.tsv: 00c6b9d0, 00c6bae0 split_unknown -> agree_descriptive; 0139c9f0 agree_unverified -> - (not a global of its own).

## Gates (evidence/)
- GRADE_new_{ns,st}: 5 x RELOCATION_MATCH PASS, strict and non-strict (HEAD strict: 5 LEAF_MISMATCH, the old partial leaves).
- GATES.txt: relsym 0 problems; pk_all no new NEQ (only gained symbol: the inline IsLPFiltering, NOADDR).
- CENSUS_salsw_filter.txt: 43 landed sources naming these classes, 0 CLFAIL; only the 5 replaced rows define or reference any old
  or new spelling.
- PK_B_00c5b7c0.txt: B's Update object with this run's selves simulated: its pick-any StereoFilter copy is EQ to 0x00C5AFC0.
- SDK_RELOCS.txt: the SDK release REL32 offsets of the seven voice/filter members, the COMDAT selections, and the HELD callee pins
  (SetNextPlayBuffer: every SDK relocation offset lands on the retail call at the same offset). VOICE_CASCADE_CENSUS(+_syms).txt.
  PURITY.txt: HEAD / new identical (StereoFilter genuine, the four filters retail_asm).
- TRACKER_salsw_filter.txt (3 moves, as EXPECTED_MOVES), CALLERS.txt, land_check_pre (stops at the claim), land_check_rest PASS.

## Landing
After c298 (independent of it and of the marker). Then the coordinator applies DESCRIPTIVE_NAMES (root) for these 5 addresses.
Follow-ups (root FLAGS / HEADER_REQUESTS / DEBT): the header's inline StereoFilter body should become a declaration once this lands
(B's object then calls 0x00C5AFC0); 0x00C6B9A0 (??0CStateVariableFilter@@QAE@XZ, bound by 00c5b1a0) is the SDK ??0CSalSwFilter@@QAE@XZ.
