# B12A landing, 2026-12-08 (Account B): 0x00C5B7C0 CSalSwBaseVoice::Update

The row was matched in B12A run 2 (1 grade: the wfm1 source, stock flags and headers). It waited for A's SalSw respells, which NFB4's voice0
landing finished ("0x00C5B7C0 is free", COORDINATION_LOG).

- **Grade:** RELOCATION_MATCH under strict headers. The production-linked test (park50 whole-voice update) passes, LINK_FAILs without the row
  object, and its mutant fails.
- **One RELOC_NAME warning:** `?GetDesc@CSalBufferBase` -> 0x00C3C4A0, a folded 4-byte accessor that HEAD already binds with this spelling. It
  was accepted earlier.
- **Removed binding:** per A's instruction, the binding the lander added for `?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A` at
  0x0143BF68 was removed after landing. That address already carries a stand-in global spelling, and a third name would break the
  one-address-one-name rule.
- **New bindings:** CalcParams 0x00C5ACB0, CopyChannel 0x00C5CF90, and ProcessSamples / ProcessSilence / SetNextPlayBuffer / StereoFilter
  (already respelled by NFB4).
  - 0x00C5ACB0 now has two names: ScheduleSound (binder 0x00C5B250) and CalcParams. Its CalcParams respell is already queued (land1115gb).
- **Pick-any:** rerun 2026-12-08 on the lander's object ($S/land/c5bw/.../00c5b7c0.obj, after NFB4's respells). pk_all: 1 EQ (the leaf-called
  StereoFilter 0x00C5AFC0), 27 NOADDR, 0 NEQ. pass26 pickany_vs_retail: StereoFilter EQ.
- **Regrade:** after the hand-edited reloc_bindings it is still RELOCATION_MATCH (`--recheck-landed`, strict; no includers).
- **Name:** a one-source GameCODA SDK name, with a descriptive_names line.
