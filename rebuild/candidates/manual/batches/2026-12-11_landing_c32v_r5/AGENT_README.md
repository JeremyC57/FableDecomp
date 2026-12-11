# C32V run r5: two new rows from Codex pass 32 bucket A whose extent ends in code (BOUNDS lines)

Rows: 0x0099E690 GFCharStringToFloat (180 B), 0x006BB390 CGameTimeManager::IsTimeBetween (265 B). Both are RELOCATION_MATCH. Both are new rows
(no build_candidates.ps1 entry): route R56-2 (`session_kit/batch_template.sh`). Sources and tests are Codex's, unchanged.

## Extent (BOUNDS.tsv)
Each row ends before the next manifest start, and real code follows it, so each lands only with that start catalogued:
- 0x0099E750, 152 B, `FUN_0099e750`. It follows 0x0099E690. The manifest line 0x0099E690 GFCharStringToFloat says 344 B, which was too long:
  the row is 180 B, and manifest-gaps.tsv already records host 0x0099E690 trimmed to 180 with a 152-B gap at 0x0099E750.
- 0x006BB4A0, 265 B, `FUN_006bb4a0`. It follows 0x006BB390. The manifest line says 537 B (Game_IsTimeOfDayInRange); the row is 265 B, and
  manifest-gaps.tsv records the trim and the 265-B gap.
Both starts are in function_partition/UNREFERENCED_INCOMPLETE_0*.tsv (status MISSING, no manifest row). No name is known: FUN_ stand-ins.
The coordinator writes boundary-starts.tsv / functions.tsv and the two manifest lengths (344 -> 180, 537 -> 265).

## Other lines
- MANIFEST_RELABEL.tsv: one line, 0x006BB390 `anonymous namespace` / `Game_IsTimeOfDayInRange` -> CGameTimeManager / IsTimeBetween.
  0x0099E690 keeps its manifest name.
- TABLE_CHANGES.tsv: none. Every relocation pair is bound at HEAD.
- No T3 line, no DESCRIPTIVE line (both names are in Ego_r + FableWin), and no catalog flags beyond the defaults.

## Gates (evidence/GATES.txt)
Strict headers + strict leaf, and again non-strict, on each row's own `// Flags:` (sweep off). Both tests `#include` the row source and print
`<addr>_TEST PASS`. Purity genuine; no banned text. pk_all: 0 NEQ. Link: 2 definers compiled, 0 duplicates. objcheck9 clean; no vftables.
Tracker: 0 moves, 0 new splits (both rows are already agree_pdb through their callers' bindings). Ownership: no T3 line, lock or open claim.

## Left out of this run, with the deciding gate (C32V HELD.tsv)
These rows came from the same "CODE tail" group. Their BOUNDS lines were ready, but another gate fails:
- 0x00871A80, 0x00A36A80, 0x00A68DE0: strong duplicate (LNK2005). The full definer set (the rows' own definers plus the landed rows at pk_all
  EQ addresses) finds a landed NODUPLICATES definition of a header inline that the row object emits as pick-any:
  - 0x00871A80: `GetSubDef<CSpecialEffectsDef>`, landed at 0x00669580.
  - 0x00A36A80: `C3DVector::Initialise` (0x0043CE90) and `CCharString::GetCRC` (0x00404310).
  - 0x00A68DE0: `CVolumeTexture::Lock` (0x00A685E0).
- 0x007FF2F0: pk_all. `??_GCCharString@@QAEPAXI@Z` reads NEQ (28 B against the compiled 30 B) at 0x004509F8 and 0x00CD22A4. Those are two
  landed rows whose self symbol is that `??_G`.
- 0x00A868C0: T3 reservation. T3_PORT_QUEUE nf298 entry 10 names it, and landing the row does not close that line. The landed caller
  0x00A86B30 still binds the stand-in `?Calculate@CPhysicsFacesSegmentBranch@@SI...`, so the address stays split_fixable. Closing it needs
  a unit with that caller's respell.
