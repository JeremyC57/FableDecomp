# C32X run d6bn: Codex row 0x00A571A0 as an Option S thin row (unit REGATE:D6, 2 of 6; after runs/d6b)

New row: `C2DLineF::GetPointOnLine`, leaf `?GetPointOnLine@C2DLineF@@QBEMABVC2DVector@@AAV2@MPAV2@PA_N@Z` (Ego_r + FableWin).
- **Source:** Codex's option-s thin row. Its own `// Leaf:`, an `Option S` comment and `#include` of the owner 0x00A57140 source (runs/d6b).
- **Test:** Codex's option-s test. It declares the member from engine/C2DLineF.h and links the row (hostmodel `links-row`). Codex reports
  32,768 cases over the five return paths and both optional pointers (not recounted here), and prints `00a571a0_TEST PASS`.
- **Catalog entry:** Codex's option-s/catalog-entry.ps1 (Module C2DLineF; the paths above). No catalog, manifest or table change.

## Gates
Graded in a sandbox of the base with d6b's owner source (tools/mkrun_sbx.sh, WR=sandbox).
- RELOCATION_MATCH strict and plain; test PASS. Purity genuine/genuine. No banned text. No warnings.
- **pk:** 1 EQ / 11 NOADDR. Gained-copy check: 0 holds (evidence/GAINED.txt).
- objcheck9: 0 bad.
- **Link:** `own_dups=2` against the owner object (link_00a571a0.txt, mkfiles reports `link: FAIL`). These are the two strong definitions of
  the same TU: the Option S thin-row case (z1 0x009C7900, 0x00838740). Link and census sets take one object per TU.
  - Both COMDATs (GetPointOnInfiniteLine, 90 bytes; GetPointOnLine, 654 bytes) have the same sha1, with relocation fields zeroed, in the
    thin row object, the sandbox owner object and run d6b's owner object (work/comdat.py).
- **s_unit_check** (sandbox catalog with the new entry, `--objdir` on this run's objects): `OK owner 00a57140 ... members 00a571a0 (objects:
  DEF checked)` (evidence/S_UNIT_CHECK.txt). The three FAIL lines there are other, pre-existing units.
- **Tracker:** 0 moves. The target is already agree_pdb through the table at the base.
- T3_PORT_QUEUE: no line for either address (case-insensitive).

## Landing order
After d6b, in the same landing.
