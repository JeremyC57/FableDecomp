# run mix3d (agent NFB28, 2026-12-09): slot 24 of the CSalSw3DVoice table, ?Mix@CSalSw3DVoice, and its sibling ?ProcessReverbMix (2 rows)

**Needs at landing:** HEADERS/engine/CSalSw3DVoice.h (A's header; add-only, +7 lines, one opt-in FABLE_RETAIL_CSALSW3D_REVERBMIX);
TABLE_CHANGES 1 delete + 1 add; relabel 2; DESCRIPTIVE_NAMES 2 (both replace existing libpk-style lines, by address). No catalog change
(0x00C54F30 keeps /GS), no T3 line, HAND_TABLE_CHANGES empty. Independent of runs oal23 / oal2d_gb. Base: wt_BEH69 = main at e7eb469b38
(u2a landed). Closes HELD 0x00C54F30 (F-NFB26-2) and the last open slot named in the nfb27_u2a README for 0x012B8AE0.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C54F30 | `?MixBlock@CAudioSource@@QAEXPAVCAudioRingBuffer@@PAX_N@Z` -> `?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z` | on engine/CSalSw3DVoice.h + CSalRender.h; /GS |
| 0x00C54EA0 | `?ApplyVolume@CAudioSource@@QAEXPAX@Z` -> `?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z` | on engine/CSalSw3DVoice.h |

## Evidence (verified)
- 0x00C54F30's only retail reference is 0x012B8B40 = slot 24 of `??_7CSalSw3DVoice@@6B@` 0x012B8AE0, the Mix slot (SDK table).
- Sibling identity (checked first, as the brief asks): 0x00C54EA0 has one caller, 0x00C54FD2 in 0x00C54F30. The SDK 2.10 SalSw3DVoice.obj
  `?Mix@CSalSw3DVoice` COMDAT (evidence/SDK_MIX_RELOCS.txt) has the call sequence `?Process@CSalIIRFilter@@QAEXPAFPBF@Z`,
  **`?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z`**, `?Process@CSalIIRFilter@@QAEXPAF@Z`, renderer slot 2 (`call [edx+8]`),
  `?Remove@CSalSwBuffer@@QAEXI@Z`; retail has the same sequence with 0x00C54EA0 in the second place and the same argument (the processed
  frame). No other private member of the SDK object takes one `const short*`.
- sdkcmp2 (evidence/SDKCMP.txt): Mix 177 v 245 bytes, 19 structural differences (retail adds the /GS cookie and an EAX-version arm);
  ProcessReverbMix 129 v 129 bytes but 29 structural differences. Both names therefore take basis slot-position (R-NFB26-1), as the 2D
  twins 0x00C5C800 / 0x00C5C880 (RN-NFB27-1).
- Member offsets used are the header's: m_pRender +0x220, m_filterDirect +0x224, m_filterEnvironment +0x230, m_gainEnvironment +0x23C,
  m_gainEnvironmentNew +0x23E, m_bUpdateEnvironmentGain +0x240; the renderer call is CSalRender::Process (slot 2); the buffer read is the
  header's inline CSalSwBuffer::GetReadBuffer (pk NOADDR: an inline with no retail address claimed).

## Tables
- delete `?ApplyVolume@CAudioSource@@QAEXPAX@Z 00c54ea0 00c54f30`, add `?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z 00c54ea0 00c54f30`.
  Census (rule a): `ApplyVolume` occurs in no landed source outside the two run rows; no witness to move.
- Unchanged lines still witnessed by 0x00C54F30: the two `?Process@CSalIIRFilter` lines, `?g_pEAXManager@@3PAVCEAXManager@@A`,
  `?Remove@CSalSwBuffer@@QAEXI@Z` (witness control reproduces them).

## Not clean / inferred
- Stand-in callee spellings kept (not this run's cut): the platform global as `g_pAudioMaster` (0x0143BC2C; the SDK's g_pSal), the EAX
  global `g_pEAXManager` (0x0143BB70), the mixer kernels as `CVolumeScaler::Ramp / Scale` (0x00C6AC90 / 0x00C6AC60; the 2D twin spells
  them CSoftwareMixer::MixMonoRamped / MixMono). Flag F-NFB28-3; debt D-NFB28-2.
- The mix-buffer argument is typed through a row-local stand-in (`int* m_mixBufs[4]` at +4 of the +0x58 object) so that it binds to
  CSalRender::Process's `int*(&)[4]`; the SDK reads it through CSalMixer::GetMixBufs.
- Parameter names are descriptive.

## Gates
See evidence/GATES.txt.
