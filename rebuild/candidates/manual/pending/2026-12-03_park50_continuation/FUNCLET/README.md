# UNITS/FUNCLET (P50AUDIT, park50 audit fix, 2026-12-03): 0x01212472 EH-unwind funclet of CAudioResources::UpdateSourcePositions

One row, land_scripted run dir. Lock P50AUDIT on 01212472 (released at hand-back).

**Landing order (required): apply relabel.tsv BEFORE land_all lands this run.** recheck.py sets `funclet_offset` only when the
catalog name contains `Unwind@` (recheck.py line 57). The catalog name today is `Unwind01212472`, so if the relabel ran after the
land stage (land_all's default order), the landing recheck would compare the whole 445-byte parent object against the 21-byte oracle
(HEAD grade DIFFER(445v21)) and hold the row. With the relabel first, a landing-faithful recheck (unmodified recheck.py run in a
shadow root whose only changes are this relabel and this row: evidence/vland_landing_shadow_*.log) grades RELOCATION_MATCH PASS
non-strict and strict. Command: `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/relabel_tab.py <relabel.tsv>` (or
put the line in `<L>/relabel.tsv` and run relabel_tab.py by hand before land_all).

Change: the row gets the standard funclet header every other landed funclet uses (parent, offset, the `funclet block offset 0x0` Grade
line), with the parent evidence re-read from Fable.exe: FuncInfo 0x0136BBA0 (magic 0x19930520, maxState 1, unwind map entry
(-1, 0x01212472)); the 21-byte block is the unwind action (lea ecx,[ebp-0xCC]; jmp) plus the __ehhandler thunk 0x0121247D (mov eax,
0x0136BBA0; jmp), which the parent's prologue at 0x00C1C460 pushes (push 0x0121247D). Offset 0x0: 0x01212460 (8 bytes) + its thunk
(10 bytes) end at 0x01212472, the start of this parent's block. Test: HEAD's (it includes the parent test and prints the pattern).

Tracker: 01212472 agree_unverified -> agree_std (the funclet closure, the same status as sibling funclet 0x01212487 of the same class).
My first written expectation (evidence/EXPECTED_written_at.txt) said agree_pdb; the measured agree_std is the status every landed
CAudioResources funclet has, so EXPECTED_MOVES.tsv records agree_std. 0 other moves, 0 new or wider splits.

relabel.tsv has no header line on purpose: relabel_tab.py reads every line as (address, module, name) and asserts on a header.
