# Kit P2_VIL_2: CTCVillage::RemoveVillageMember takes its PDB name and signature, 4 rows, 1 tracker move

Producer P2 (PLAN6, lane C units), queue unit class:CTCVillage (symbol-map unit 004). Built at 58fd44347b with `respell_batch.py prep` /
`build --headers` (4 rows proven, 2 renames, 1 self respell, 2 table lines, 0 left, tracker check matches 1 move).

- **RemoveVillageMember (0x0065B6DD).** Ego_r.pdb (tc_village.obj, 0x0069E309), FableWin.pdb (0x0215C07F) and Ego_d tc_village.obj all
  name `?RemoveVillageMember@CTCVillage@@QAEXABVCThing@@@Z`. Address match: the symbol map places it at P1 by the confirm rule (every name
  this retail body references, RemoveThingFromAllTasks and the six list find/erase instantiations, is referenced by that Ego_r donor
  function); the landed row's own identity note already named it; thiscall `ret 4` with a `const CThing&` forwarded to
  `RemoveThingFromAllTasks(const CThing&)`; its one caller is CTCVillageMember::OnKill; and it is the only Ego_r tc_village.obj member with
  no retail home. The old name RemoveThingAndUpdateCameraPoints is in no PDB name set (only non-PDB labels: forge autoname, manifest sync,
  engine_api).
- **Self row.** The local declaration and the definition are respelt; a `// Leaf:` line and the identity note are added. Code bytes unchanged.
  The file keeps its path `CTCVillage_RemoveThingAndUpdateCameraPoints_0065b6dd.cpp`.
- **Header `engine/CTCVillage.h` (FABLE_RETAIL_CTCVILLAGE_VSLOTS3).** The declaration `RemoveThingAndUpdateCameraPoints(CThing*)` becomes
  `RemoveVillageMember(const CThing&)`, and its comment no longer cites Ego_r.pdb for the old name (that citation was wrong). The two other
  includers that preprocess differently, OnInitialActivate 0x0065CE88 and GetInterfaceType 0x0066122A, prove object-equal.
- **Caller CTCVillageMember::OnKill (0x007EE4D0)** calls `RemoveVillageMember(*ParentThing)`. Before this kit it bound the `PAVCThing`
  spelling, which no row defined; it now binds the self's own symbol. Code bytes unchanged.

**Finding.** The header's citation of Ego_r.pdb for `RemoveThingAndUpdateCameraPoints` was wrong; the symbol map's RemoveVillageMember is
right. Twelve landed std::find / list::erase rows (0x004B7CA0, 0x0065DDB0, 0x0065DE1D, 0x0065DEE4, 0x0065DF69, 0x0065E073, 0x0065E6B8,
0x0065E6ED, 0x0065E722, 0x0065E757, 0x0065E78C, 0x0065E7C1) still say RemoveThingAndUpdateCameraPoints in their identity comments only;
a later comment pass can respell them.

**Addresses taken.** 0065b6dd (lane C / P2).

**Moves (1).** 0065b6dd: split_unknown -> agree_pdb.

## Landing
- Queue subject: `land: P2_VIL_2, CTCVillage::RemoveVillageMember takes its PDB name and const CThing& signature in the row, the shared header and its OnKill caller, 4 rows, 1 tracker move (PLAN6 kit P2_VIL_2)`
- Body: `All three PDB name sets name 0x0065B6DD CTCVillage::RemoveVillageMember(const CThing&); the old RemoveThingAndUpdateCameraPoints was in none, and the header's Ego_r citation for it was wrong. The self row, the VSLOTS3 declaration in engine/CTCVillage.h and CTCVillageMember::OnKill take the PDB spelling, so the caller now binds the self's own symbol. Built at 58fd44347b: 1 move to agree_pdb.`
