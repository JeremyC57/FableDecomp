# Landing def68_sbuf (2026-12-09): 0x00C26240 is CStreamBuffer::GetData (descriptive)

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 2), coordinator account A. Agent README: AGENT_README.md.

- Self respell: `?Call@CAnimFilterOfGroup@@QAEHPAVCAnimationEntry@@@Z` (a wrong propagated label) ->
  `?GetData@CStreamBuffer@@QAEJPAUCSoundEventManager@@@Z`, the spelling the landed caller 0x00C271F0 already binds. Descriptive name
  (libpk has no PDB; basis `style`, line added). Re-ported on libpk/CStreamBuffer.h + libpk/CSoundEventManager.h: strict HEADER_POLICY ->
  RELOCATION_MATCH PASS. Test rewritten to model the real function (same pass string).
- Header `libpk/CStreamBuffer.h`: add-only opt-in `FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA`; size assert pinned with
  FABLE_STATIC_ASSERT_AT(14). Coordinator ppid in PPID.txt (differ_raw=0).
- Table: 1 delete (the invented `?Compute@SubObjectAt360@@QAEHH@Z` binder at 0x00C28380).
- Gates: in GATES.txt.
