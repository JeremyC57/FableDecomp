# run calc (agent NFB30, 2026-12-09): ?CalcParams / ?UpdateQueue of CSalOpenALVoice with their two callers (4 rows; closes D-NFB29-1)

**Needs at landing:** TABLE_CHANGES 2 delete + 2 add, relabel 2, DESCRIPTIVE_NAMES 2 (replace the style lines of 0x00C72E00 / 0x00C72C40 by
address), self_symbols lines replaced by the lander. No header, catalog or T3 change; HAND_TABLE_CHANGES is empty. **No new macro.**
Base: wt_BEH69 = main at 3174c50683. Stacks on nothing unlanded (NFB29's runs pq and update are landed).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C72E00 | `?ApplySound@CAudioSource@@QAEXPAVCAudioObject@@_J@Z` -> `?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z` | self onto engine/CSalOpenALVoice.h (m_rtRelease, m_ffStatus, m_ffParams, m_uiVoice; virtual Is3D in place of the stand-in IsHardware); the platform object through B's engine/CSalOpenAL.h (GetOpenAL().GetUpdateFlags() / SourceI) in place of the row-local CAudioContext |
| 0x00C72C40 | `?QueueNextBuffer@CAudioSource@@QAEJPAVCircularQueue@@_J_N@Z` -> `?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z` | self onto engine/CSalOpenALVoice.h (m_uiVoice, m_nQueueAdd, m_nQueued; virtual GetBufferID in place of the stand-in PrepareBuffer; CCodaBufferQueue::GetSize) |
| 0x00C72FE0 | `?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` (unchanged) | calls CalcParams / UpdateQueue of its own class; the binder struct CAudioSource is gone |
| 0x00C73050 | `?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` (unchanged) | the same; flags `/d2inlT145` unchanged |

## Names (one source each: inferred, not proven)
Both bodies are the SDK's instruction sequences when the compare is bounded to the catalog length (evidence/SDKCMP.txt): CalcParams 475
bytes both, 179 / 179 instructions, 0 structural, 4 layout-only differences; UpdateQueue 186 both, 71 / 71, 0 structural, 10 layout-only.
The SDK bodies of PlayQueue and Update relocate to these two symbols at the sites where retail calls 0x00C72E00 / 0x00C72C40
(evidence/SDK_RELOCS.txt), and those are the only retail call sites (callers.py: 0x00C7300B, 0x00C73068; 0x00C73036, 0x00C73213).
Basis `one-source:gamecoda-sdk` (RN-NFB29-1). No PDB set has either name. Access (private) and the parameter types come from the SDK
symbols only.

## Header use (no change)
The four rows define B's existing opt-ins `FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31` + `FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31`
(with `FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26` and `FABLE_RETAIL_CCODACONTEXT_PROCESS`, as B's 0x00C71E10 does), which declare CalcParams and
UpdateQueue and move the PlayQueue declaration below GetBufferID. PlayQueue overrides a base virtual, so the slot order does not change:
the four rows' virtual calls (Is3D +0x14, InitPlay +0x44, Stop +0x2C, GetBufferID +0x4C) compile to the retail displacements.
engine/CCodaSource.h is included before the voice header (the PLAYQUEUE opt-in names CCodaBufferQueue).

## Tables
- Census before the two deletes (evidence/CENSUS.txt): the spellings occur in the four run rows (rewritten), their four standalone tests
  (unchanged; they model the function on their own structs and bind nothing) and in comments of five other landed rows. No other row
  binds either spelling: no witness to move.
- The ten binding lines whose witness is 0x00C72E00 or 0x00C72C40 (six CAudioSource members, three CircularQueue members,
  SourceQueueBuffers@CAudioContext) keep valid witnesses: the rows still emit those spellings through binders (witness control 12 of 12).
- 0x00C72E00 no longer references `?g_AudioContext@@3UCAudioContext@@A` / `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z`; it references B's
  `?g_OpenAL@@3VCSalOpenAL@@A` / `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z` (both already bound, witness 0x00C71870). The stand-in lines
  had other witnesses (0x00C72AF0, 0x00C558A0), so nothing is deleted. One stand-in user fewer on each address; both still have two spellings.

## Not clean / inferred / debt
- **Stand-in callees stay** (binder structs, spellings unchanged): the SDK relocations name all of them at the same sites, a one-source
  lead for later cuts (flag F-NFB30-1): 0x00C72AF0 InitParams, 0x00C720C0 CalcLevelEnvDecay, 0x00C72200 CalcLevelEnvelope, 0x00C71F10
  UpdatePitchLFO, 0x00C71F80 CalcPitchLFO (all CSalOpenALVoice), 0x00C880A0 `?CalcParams@CSalOpenAL3DVoice@@QAEXPBVCCoda3DSource@@I@Z`,
  0x00C733D0 `?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z`, 0x00C44430 / 0x00C442C0 / 0x00C442D0 IsBufferValid / GetBuffer /
  GetBufferTime of CCodaBufferQueue, 0x00C4D960 / 0x00C57690 / 0x00C4DBE0 GetError / SourceQueueBuffers / CheckError of CSalOpenAL. Bodies
  not compared here.
- 0x00C72E00 keeps the row-local layouts CAudioObject / CAudioSourceProperties / CFadeParams (the stand-in parameter types of the binder
  callees) and `g_pAudioMaster` (0x0143BC2C, the mixer-kernel cut: not mine; the SDK site reads `?g_pSal@@3PAVCSalPlatform@@A`).
- 0x00C72C40 keeps the platform's three out-of-line members under the stand-in CAudioContext / g_AudioContext (D-NFB29-2).
- 0x00C73050 still reads the source and its queue through the landed row-local layouts CAudioObject / CircularQueue (casts of pSource):
  debt D-NFB30-1 (D-NFB29-1 named this; the binder part of that debt is closed, the layout part is not).
- The tests of 0x00C72E00 / 0x00C72C40 are the HEAD standalone tests and still spell their local model `CAudioSource::ApplySound` /
  `QueueNextBuffer`; unchanged, PASS.
- Landed file names still say `CAudioSource_*`; the lander renames or keeps them (nothing includes them).

## Gates
evidence/GATES.txt (all pass; land_check pre stops only at the open claim).
