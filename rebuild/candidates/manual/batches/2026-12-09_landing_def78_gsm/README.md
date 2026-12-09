# Landing def78_gsm (2026-12-09, account A, agent DEF78): 0x0043151D self port, T3 nf291 resolved

One row, bytes unchanged. 0x0043151D's self goes from a made-up spelling (row-local `CMemoryDataInputStreamReader`, 3-parameter map) to the
two-PDB `GFSerialiseMapBinaryIn<long, CCharString, std::less<CCharString>>` its caller 0x00475026 already binds (DEF77 tm3). The rewritten
T3 nf291 line for 0x0043151D is pulled. Strict now passes (HEAD: SHARED_HEADER_AVAILABLE).
- Headers, three add-only default-off opt-ins: engine/CPersistTraits.h (`CCHARSTRING_BINARYIN_FORCEINLINE`), stlport/fable_containers.h
  (`STLP_PAIR_CONVERT_FORCEINLINE`), engine/CDataInputStream.h (`READ_ISVALIDPOSITION`). ppid over a full copy of the old include tree:
  all differing includers are either `__FILE__` path-only (same after normalising, PPIDNORM.txt) or the two tests 0x0064AE80 / 0x0064E978,
  which define `abort()` as `fixtureAbort(__LINE__)`: the 6 added lines move fable_containers.h's `__stl_throw_out_of_range` from line 2404
  to 2410, which changes only the abort code on a failure path (PPIDLINE.txt checks that this is the only difference). Tests are not byte-graded.
- Table: 3 deletes (two made-up STLport map spellings and the Reader `TransferBinaryIn` line on witness 0x0043151D) and 1 hand add (the same
  `TransferBinaryIn` line re-witnessed by A's row 0x00619620, which still binds it).
- RN78-1 (coordinator, F-DEF78-1): accepted. The row carries an explicit specialization `CPersistTraits<long>::TransferBinaryIn` repeating the
  header's generic body inside a `#pragma optimize("", on)` island, only so this size-optimised TU emits its COMDAT copy of 0x0040FE60 in
  speed mode (byte-EQ, 129 bytes; without it a 99-byte NEQ copy that postsim holds under R524-1). Same form as R46-1 (0x00A96E40, DEF47),
  in the other direction; an explicit instantiation cannot do it (tested).
- Tracker: 0043151d split_fixable -> agree_pdb; queue line 8149 closes.
- ppid coverage: the coordinator's ppid.py at landing covers direct includers and one header level (PPID.txt); the agent's full run over
  25,678 includers is kept as PPID_agent_full.txt (25,662 same, 14 path-only, the 2 tests above).

- **Logs trimmed by the coordinator.** The first landing attempt stopped at the land screen (two agent logs over 400 KB: HEADERS/logs/ppid.txt 2,253,986 B, evidence/PPID_includers.txt 2,251,502 B). Each was cut to its non-`same` lines: the 25,662 `same` lines were removed and every DIFF, same-normalised, DIFF-normalised and control line was kept verbatim, with a count line at the end. The coordinator's own ppid rerun (PPID.txt, PPIDNORM.txt, PPIDLINE.txt) is complete and is unchanged.
