# C32X run s2a: 0x00C0B570 CRampedParam::SetTarget(float,float,float) and 0x00C35290 CVirtualPlayer::SetPitch

Two Codex pass 32 rows from S2 that need no in-place companion. Both grade RELOCATION_MATCH (strict and plain) and both tests are
C32X ports that link the row object (FABLE_TEST_LINK_SUBJECT). Neither leaf is in a PDB name set, so each gets a DESCRIPTIVE_NAMES
line (00c0b570 `style`, like its landed two-float wrapper 00c0b880; 00c35290 `best-evidence:libpk-header+vtable`).

| Row | Leaf | Test |
|---|---|---|
| 0x00C0B570 | `?SetTarget@CRampedParam@@QAEXMMM@Z` | C32X port: WrapAngle, CRampedParam::SetImmediate and InvertMatrix3x4 are fixtures with the landed bodies under their retail names; 2940 ramp paths, 21168 checks (Cramer coefficients, the t<0.001 snap path, angle wrap) |
| 0x00C35290 | `?SetPitch@CVirtualPlayer@@UAEXM@Z` | C32X port: raw-buffer CVirtualPlayer, qualified call, the real kernel32 GetTickCount with a tolerance window on the first reading; 8192 paths, 24576 checks (PlaybackRate = pitch * BaseRate) |

The manifest's name for 0x00C0B570 is CAngleInterpolator::SetTarget. CAngleInterpolator is in none of the three PDB name sets
(Ego_r, FableWin, Ego_d) and not in Ego_r's struct layouts, so it does not outrank the `style` line.

## Landing order
Any order; independent of other runs. TABLE_CHANGES: 1 add (`?WrapAngle@@YGMM@Z` -> 0x00C0B4C0, witness 00c0b570; 00c0b4c0 is
already landed `agree_descriptive` under that self), tabsim 0 misses.

## Gates (evidence/GATES.txt)
- 00c0b570	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb -	pk [3 NOADDR  1leaf]	link [definers=0 no_object=0 own_dups=0]	vt []	self unchanged	warns -	test links-row
- 00c35290	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb -	pk [1leaf]	link [definers=0 no_object=0 own_dups=0]	vt []	self --->agree_unverified	warns -	test links-row
- tracker: 0 new splits; link: 0 duplicates, every definer compiled
- objcheck9's two lines are the leaves with no PDB set; both have DESCRIPTIVE_NAMES lines.
- fx/gained.py on both pk outputs: 0 holds. The three NOADDR copies of 00c0b570 (C3DVector(float,float,float), CMatrix3x4(),
  CMatrix3x4::TransformPoint) are pick-any inline header bodies with no retail address, not reachable and not leaf-referenced.
- 00c0b570's split pair 00c0b510 (`SetImmediate` vs `CInterpolatedFloat::Reset`) is already `split_unknown` at HEAD; no move.

## Tracker (evidence/TRACKER_SIM.tsv)
Simulated with DESC=DESCRIPTIVE_NAMES.tsv: 00c0b570 agree_unverified -> agree_descriptive; 00c35290 (new) -> agree_descriptive.
0 new splits.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
