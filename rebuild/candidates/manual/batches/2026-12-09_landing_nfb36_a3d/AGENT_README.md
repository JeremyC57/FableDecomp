# run a3d (agent NFB36, 2026-12-09): 0x00C880A0 to its SDK name CSalOpenAL3DVoice::CalcParams; ends the last ?GetProcAddress@CAudioContext binding outside the create unit (brief item 1)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h: one add-only, default-off block (macro FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST) inside B's
`#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31` branch, after GetHeadroomGain: under the macro EAX3SetSource takes retail's parameter
order (source, property), the order of the out-of-line copy 0x00C73380; B's line (property, source) is unchanged in the #else. ppid: all 71 includers same.
TABLE_CHANGES: 1 delete + 1 add (the self spelling of 0x00C880A0; its one binder 0x00C72E00 is in the run). 1 self respell (SELF_SYMBOLS.tsv), relabel.tsv 1 line.
DESCRIPTIVE_NAMES.tsv: 1 line (00c880a0, one-source:gamecoda-sdk). **Remove** the existing descriptive_names.tsv line 880
(`00c880a0 ?ApplyHardware@CAudioSource@@QAEXPAVCAudioObject@@K@Z style ...`; replaced by address). No T3 pull, no catalog flag change, no hand table change.
No tracker move (EXPECTED_MOVES.tsv header only: 0x00C880A0 stays agree_descriptive). **Base:** wt_BEH69 = main b88be74589, no stack.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C880A0 | `?ApplyHardware@CAudioSource@@QAEXPAVCAudioObject@@K@Z` -> `?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z` | full port onto engine/CSalOpenAL3DVoice.h, CCoda3DSource.h, CSalOpenAL.h (g_OpenAL); the row-local CAudioSource / CAudioObject / CLibpkObject1D8 / CAudioContext / g_AudioContext models are gone |
| 0x00C72E00 | unchanged `?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z` | binder only: the 3D branch calls `static_cast<CSalOpenAL3DVoice*>(this)->CalcParams(stream, flags)` instead of the row-local CAudioSource::ApplyHardware |

## Name
GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL3DVoice.obj defines ?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z; sdkcmp2 bounded to
the row length: 378 / 378 instructions, 0 structural differences, 8 layout-only. engine/CSalOpenAL3DVoice.h already declares it; the landed caller
0x00C72E00 (SDK SalOpenALVoice::CalcParams) calls it from the SDK's 3D branch. In no Fable PDB set, the FSE manifest or a retail string: one source.

## Not clean / inferred / for the coordinator
- Header: B's header (B stopped 2026-12-09; not reserved). The block is add-only and default off; the only definer is row 0x00C880A0.
- 0x00C72E00 is in B's batch 2026-12-08_landing_acctB_b12b11 (OWNERSHIP.txt); listed as asked, not reserved.
- The row does not define FABLE_RETAIL_CCODACONTEXT_PROCESS (it hides CCodaSource::GetParams on CCoda3DSource).
- The level math is spelled out on sal_round (libpk/FtoL.h) rather than calling SalMath.h sal_gainToLevel: with the call the row graded genuine
  while HEAD is retail_asm (purity classifier does not follow a helper through a function); retail 0x00C880D2..0x00C8811C inlines it. Purity stays retail_asm / retail_asm.
- Two forms: form 1 (sal_gainToLevel call) is runwork/a3d_work/00c880a0_form1_salgain.cpp in $A, not handed back.
- The GetALProcAddress / GetParams / GetCaps / GetHeadroomGain / GetOpenAL / Get3DParams / sqrt / log10f NOADDR copies are pkland notes (R524-1), not findings.
- Tests unchanged (HEAD tests; they model the functions with their own structs).
- 0x0143BDB0 is labelled g_AudioContext in the manifest while the rows bind ?g_OpenAL@@3VCSalOpenAL@@A (WARN RELOC_NAME; as HEAD 0x00C72E00). Not changed here.

## Gates
evidence/GATES.txt.
