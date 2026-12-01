# WH1A notes (wfh1, F568-1; 2026-12-01, HEAD 53ae959c97)

- One unit, UNITS/wh1a_f568_1 (0x00734320). HELD on RWH1A-1 (RULINGS_NEEDED.tsv): the port is clean except that the new object's .drectve
  gains four compiler-emitted /alternatename lines whose right-hand side is the row's own PDB self, which NF531-1 condition 2 does not allow.
- Probes to avoid the lines (work/altprobe/, scratch, not hand-back sources):
  - V1: header with the member template declared before the non-template: the lines are still emitted.
  - V3: declaration-only explicit specializations `template<> void CTCCombat::ResetBlockPercentageChance<...>();` in the row: VC7.1 C1001
    (internal compiler error).
  Two probes failed, so I stopped probing (the brief's two-failure rule).
- Found while probing: three HEAD template objects (0x00739030 / 0x00739140 / 0x00739250) already carry one /alternatename line each, for their unresolved QuerySubDefBoundary<T>; 0x00739360 (no unresolved instance) carries none
  So VC7.1 emits the line for a referenced, undefined template instance. Top-level T3_CLOSED.tsv is header-only while the unit is held (nf308 stays in the unit dir).
- Not run (pending the ruling): tracker dry run, includer objeq sample, name_gate HEAD v new, land_check pre. No EXPECTED_MOVES.tsv, because
  it must come from a measured compare. The stated expectation is in evidence/EXPECT.txt.
- Tools: tools/ = HP38's set with paths moved to this folder and the tracker base moved to g2/post_trk; job_link.sh is new (the definer link).
- Lock 00734320 taken with the marker absent and released at hand-back (LOCKS.txt).
