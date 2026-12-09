# Agent NFB33 (2026-12-09): the CSalOpenAL platform class cut, continued (resume after NFB32)

Read `BRIEF_NFB32.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB33`; `W=$S/w23/wt_BEH69` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has `batches/2026-12-09_landing_nfb32_{stop,gpa,caps,vs1,vs2}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb32/` (AGENT_NOTES.md, stage/README.md, stage/evidence/, AGENT_HELD / FLAGS / DEBT) and
  the wave README section NFB32 (rulings RN-NFB32-1..5). The work dir `$S/w23/agentNFB32` (tools, shim, runs, SDK objects) is read-only for
  you; copy its tools and repoint them.
- Check your base fully before building: header, row sources AND the oracle tables (reloc_bindings.tsv, self_symbols.tsv,
  descriptive_names.tsv) of the worktree against the main checkout's files; say what differs.
- In EXPECTED_MOVES.tsv an address that leaves the tracker has end state `None`, not `-`.
- ownchk fires on mentions in B's notes: read the matching text and say which it is (mention or landed row).
- The create / release / vftable unit (about 23 rows) is NOT yours to build: its header layout waits on B (RN-NFB31-2 / RN-NFB32-4 / -5).
- Disk is tight (about 1.5 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order (hand each closed run back at once by message)
1. Check for run gpa: regrade (read-only, HEAD) a sample of at least ten landed callers of 0x00C4D740 that bind the stand-in spelling
   `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z`, non-strict and strict, and report (no run unless one fails).
2. The buffer / error unit (GetError / CheckError tie: about 17 rows, one run or the smallest closed cuts the caller table allows).
3. Research, no run: open the SDK debug library (CodeView) and list the CSalOpenAL member names and offsets for the entry-point slots
   +0x08..+0xF4; write them to stage/evidence/SDK_SLOT_MEMBERS.tsv for the create / release unit (RN-NFB32-4).
4. 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (F-NFB32-3: not CSalOpenALReverb; ends D-NFB31-1 through 0x00C56D70), 0x00C4E1B0, then scope 3
   of BRIEF_NFB26.
Not yours: B's unmatched 0x00C72D00 / 0x00C733D0 / 0x00C6AD10, 0x00C5CA00 and 0x00C330F0 (no landed row), 0x00C55850 (no manifest row;
flagged to the owner), the mixer-kernel cut behind 0x0143BC2C.
