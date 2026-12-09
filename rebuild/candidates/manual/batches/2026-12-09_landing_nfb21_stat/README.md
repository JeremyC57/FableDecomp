# Landing nfb21_stat (2026-12-09): the CSalSwBaseVoice static buffers take their SDK definitions (SalSw step 03, sub-run 1; R-NFB2-2)

Agent NFB21 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB21.md`, SalSw wave), coordinator account A. Agent README: AGENT_README.md.

- The four static-storage rows come from one SDK source: `CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer;` and `...::m_ProcessBuffer;`.
  Existing opt-ins only; no header change.
- Selves, numbered as in SDK SalSwBaseVoice.obj:
  - 0x01224BE0 `_$E1` (unchanged);
  - 0x0122AE40 -> `_$E2`;
  - 0x01224C00 -> `_$E4`;
  - 0x0122AE50 -> `_$E5`.
- So 0x0143BF68 = m_ProcessBuffer and 0x0143BF88 = m_FormatBuffer.
- Table:
  - 3 deletes: the stand-in ctor `??0CStatic_00c5d0a0` and both stand-in statics.
  - 5 adds: `??0CSalSwBuffer@@QAE@XZ 00c5d0a0`, `?m_FormatBuffer@CSalSwBaseVoice@@1VCSalSwBuffer@@A 0143bf88`,
    `?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A 0143bf68`, `_$E2 0122ae40`, `_$E5 0122ae50`.
- Gates:
  - pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21.
  - Tracker: exactly the 2 expected moves (01224c00 / 0122ae50 standin -> agree_unverified). The `_$E1` / `_$E2` rows stay standin,
    because many files share those static names.
  - pk --leaf OK, 0 NEQ; re-witness 5 of 5; post PASS.
  - Strict: LEAF_MISMATCH -> RELOCATION_MATCH.
- B's 0x00C5B7C0 is untouched. Its reference to `m_ProcessBuffer`, unbound until now (F-NFB4-2), is bound by this run's add, and pk on its
  object is unchanged (evidence/B_FIXEDPOINT.txt). F-NFB20-3 closes.
- The users keep g_mixRing / g_monoRing until sub-run 2 (the forced flips), which is not started.
