# proposals/u6 (C27): gated, NOT handed to land (RULINGS_NEEDED C27-R1)

Rows 0x008D99B0 / 0x00972340 (target 0x008C33E0 GetSubDef<CJackOfBladesBattleDef>), land_scripted shape (rows/, orig/, head/payload.json, tests/ empty).
- vland --recheck-landed HEAD v new: RELOCATION_MATCH / PASS both rows both sides (evidence/vland/).
- objcmp: leaves RAW_EQUAL 326/326 and 142/142, relocation offsets equal; the one moved relocation each is the GetSubDef call (evidence/callee/*_diff.txt).
- .drectve equal (the header body is visible, so no /alternatename line). name_gate FAIL(10)->FAIL(7), FAIL(9)->FAIL(6). strict not worse.
- pk_all --leaf (evidence/pk/): 0 NEQ on both rows; the gained ??$GetSubDef@VCJackOfBladesBattleDef@@... copy reads EQ 182/182 at 0x008C33E0
  (leafref y, reach y: R524-1 met); the other gained pick-any names (CDefPointer members, AddRef, SetDynamicCast, Assign) are untabled, NOADDR n/n.
- Definer link (evidence/link_C27_expected.txt written first; link_C27*.txt): C27 0/0; plant 2/1 (HEAD's strong stand-in body + self, new self);
  C27def (+ the target's HEAD object) HEAD 0 / new 1: ??$GetSubDef@VCJackOfBladesBattleDef@@@... is a STRONG explicit specialization in the
  target row and a pick-any COMDAT in the rows' objects. C27def2 (+ the landed 0x00973DC0, which already carries the same copy) HEAD 1 / new 1.
  Count note (2026-12-02, after the run): I predicted 2 and 3 duplicate lines; link.exe reports one line per symbol, so it read 1 and 1.
- NOT run (held): tracker dry run, apply_table --dry, laymove. Run them if C27-R1 says land.
