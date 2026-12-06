# runs/thingnoise_implicit (agent DEF5, 2026-12-06): the CThingNoiseDef def unit onto the R1 implicit ctor (R5, owner ruling R1)

land_scripted run dir, 3 rows, 1 unit (0x0045C5F6 + thin rows 0x00455EF0 / 0x0045C5DA), worktree 82b7bd14e9.
- **Why:** BRIEF_DEF5 R5: 0x0045C5C1 CThingNoiseDef::Alloc in the implicit-ctor form, as the thin include row of the unit. engine/CThingNoiseDef.h
  (FABLE_RETAIL_CTHINGNOISEDEF_VIRTUAL_MODEL) spells `CThingNoiseDef() { }` (user-declared inline); Ego_r.pdb and FableWin.pdb type records mark all
  four special members of CThingNoiseDef compiler-generated (agentBEH/pdbq types dumps, gen/pdbcls.py). So the unit is not yet the R1 form.
- **Change:** header: new add-only opt-in FABLE_RETAIL_CTHINGNOISEDEF_IMPLICIT_CTOR wraps that line (#ifdef: comment only; #else: the line).
  Unit row 0x0045C5F6: `#define FABLE_RETAIL_CTHINGNOISEDEF_IMPLICIT_CTOR` + an R1 comment. Thin rows: text unchanged.
- **Grades (gen/grade_run2.sh: vland --recheck-landed, HEAD and new, non-strict and strict):** all three RELOCATION_MATCH PASS in all four;
  WARN lines identical before / after (RELOC_NAME on ??1CThingBaseDef, STANDIN_LEAF on 0x0045C5DA: both pre-existing).
- **Object identity (evidence/comdat_identity_0045c5f6.txt):** all 15 defined symbols of the strict HEAD v new objects hash equal (objdump -dr
  incl. relocations); the symbol tables differ only in the .file path; .drectve equal.
- **pk_all --leaf HEAD v new (evidence/pk_*):** NEQ 0 / 0 for all three; no gained or lost copy.
- **Table:** no change. **Tracker:** no move expected (not measured in a sandbox). Then batches/b10 (the Alloc thin row 0x0045C5C1) BEST AFTER.
- **land_check pre:** PASS (evidence/land_check_pre.md).
- **What the thin-row grades compiled:** 0x00455EF0 / 0x0045C5DA `#include "../src/compiled/.../0045c5f6.cpp"`, which in the worktree is the HEAD
  unit, so their "new" grades are HEAD's object again; their evidence for the new unit is the unit object's identity (15 COMDATs equal).
