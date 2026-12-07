# BEH51 run uLU: CThingManager::OnLevelsUnload 0x00525CD0 and its TU (5 rows)

| row | what |
|---|---|
| 0x00525CD0 | port: engine/CThingManager.h (new add-only `FABLE_RETAIL_CTHINGMANAGER_LEVELSUNLOAD`: OnLevelsUnload / OnLevelUnload / private SaveThingsOnLevelReadyForUnloading, Ego_r + FableWin), engine/CThing.h `ORIGINAL_VTABLE` (slot 43 OnLevelUnload), STLport vector<long> / vector<CThing*>, DEF42's `_MEM_FUN_PTR` / `_MEM_FUN1_PTR` / `_BIND2ND` / `_FOR_EACH_BODY`. Self CLongVector -> PDB. |
| 0x005271B0 | the made-up `CSlot43Owner_Retail::func_005271b0` / `CThing::PrepareForLevelUnload_005271b0` -> `??_9@$BKM@AE`, the VC7.1 vcall{172} thunk of &CThing::OnLevelUnload (CThing slot 43 = 0x004C77D0; the 0x0043E420 Option S thin-row form, including 0x00525CD0's TU). |
| 0x00525D90 | R37-4: the strong OnLevelsUnload stand-in is gone; the row includes 0x00525CD0's real source (same retail TU), so its OnLevelsUnload copy is EQ 0x00525CD0. |
| 0x005252B0 | self respelt public pointer form -> PDB `AAEXJ_NAAV?$vector...` (private, by reference) on its row-local model; bytes unchanged. |
| 0x004FEEC0 | CRegion::Maps as engine/CArray.h CArray<long>: the OnLevelsUnload call binds the PDB spelling, not the made-up `ABUCLongArray` (T3 nf310 line for 0x00525CD0). |

Table: 2 replace (`PrepareForLevelUnload_005271b0` -> `??_9@$BKM@AE`; the CThingVector SaveThings spelling -> PDB), 1 delete (the CLongArray
OnLevelsUnload line). relabel 0x005271B0 -> CThing / vcall{172} (the 0x0043E420 form). T3_PULL: nf310 line for 0x00525CD0 (verbatim).
EXPECTED_MOVES: 0x005252B0 split_unknown -> agree_pdb, 0x00525CD0 split_fixable -> agree_pdb, 0x005271B0 split_unknown -> agree_std.

## The stand-in that stays (RULINGS_NEEDED R51-A)
Bisect (BEH51, scratch): DEF42's probe matches; the same body on the shared headers matches as long as a SaveThingsOnLevelReadyForUnloading
body is visible in the TU; with a declaration only, the frame grows 8 bytes and the collected vector is reloaded after every call (escape;
GOTCHAS 91 / 255). Retail's real body is 0x005252B0, whose row is a local model with its own same-TU stand-in for 0x005239C0 (RuntimeSaveEntities,
nf306), which has its own stand-ins (0x00521EB0 / 0x00522160): the honest whole-TU chain is out of reach here. So 0x00525CD0 keeps a minimal
same-TU stand-in (push_back only, no made-up callee) under the PDB spelling, as HEAD kept one under the CThingVector spelling. pk: that
76-byte strong copy reads NEQ at 0x005252B0 in 0x00525CD0 (HEAD: the same NEQ under the old spelling), in 0x00525D90 (in place of R37-4's NEQ
OnLevelsUnload copy, now EQ) and, gained, in 0x005271B0 (not reachable from the thunk). Every other copy in the five objects is EQ (no EQ_AMBIG).

## Gates
- Grades (logs/vland_g.log; strict headers logs/vland_s1_strict.log): RELOCATION_MATCH / MATCH + test PASS on all 5, strict leaf; 0x00525CD0 /
  0x005271B0 / 0x00525D90 also strict headers. 0x005252B0 / 0x004FEEC0 are row-local models (HEADER_POLICY under strict headers, as at HEAD).
  The includers 0x005271B0 / 0x00525D90 were graded with a copy of the new 0x00525CD0 source at the include path (work/uLU/gradeaid, not part of
  the run): at landing the include resolves to the landed file.
- pk_all (PK_post.tsv vs evidence/PK_head.tsv): as above; 0x005252B0 / 0x004FEEC0 unchanged (005252B0's pre-existing SavePersistentState stand-in).
- vtgate2: GATE2 OK (no vftable emitted). hdrcheck2: default and every pre-existing macro `=same`; the new LEVELSUNLOAD reads DIFF on its own
  (R50-2 case). Includer proof 108/108 SAME.
- Relocation symbols (logs/relocs.txt): all bound or bound by this run's table lines; 004FEEC0's other symbols unchanged.
- Callers (evidence/callers_scan.tsv): E8/E9 + imm32: every caller of 0x005252B0 / 0x005271B0 / 0x00525CD0 is in this run.
- land_check pre: stock stops at `holds: no claim line starts with 'BEH51'`; the no-claim copy with T3PORT=00525cd0:nf310 (the line in
  T3_PULL.tsv) PASS. With the line pulled and a claim line, the stock check should pass the same stages.
