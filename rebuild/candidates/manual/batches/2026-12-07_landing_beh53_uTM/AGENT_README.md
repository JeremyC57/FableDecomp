# BEH53 run uTM: the thing_manager.obj chain as one Option S unit (16 rows); supersedes BEH52's held uLU

The thing_manager.obj owner 0x00523CF0 (RuntimeSaveGamePersistentEntitiesInLoadedMaps, which already held the real 0x00521EB0 /
0x00522160 saver bodies on the shared headers) gains the real bodies of RuntimeSaveEntities 0x005239C0, SaveThingsOnLevelReadyForUnloading
0x005252B0, OnLevelsUnload 0x00525CD0 and OnLevelUnload 0x00525D90, in retail order. The four addresses become thin rows that include the
owner (GOTCHAS 528). Every same-TU stand-in of the chain is gone: 0x005239C0's saver stand-ins and made-up helpers, 0x005252B0's
SavePersistentState, and the SaveThings stand-in that held uLU (R51-A / R52-1). uLU's other two rows ride along unchanged: 0x005271B0 in the
R48-3 helper form and 0x004FEEC0 with CRegion::Maps as CArray<long>. Nine owner includers are in rows.txt with their source unchanged; only
their tests change (see below).

| row | what |
|---|---|
| 0x00523CF0 | owner: new bodies plus their macros (`_RUNTIMESAVEENTITIES`, `_SETLEVELSCRIPT`, `_CTHINGMANAGER`, `_LEVELSUNLOAD`, `_LEVELUNLOADFLAGS`, `_LEVELPERSISTENCE`, `IS_THING_ALIVE_PASS30`, `_GETCLASSLIST`, `CQUESTMANAGER` + `_ONDEACTIVATEENTITY`, def42's STLport functors + fable_algorithm.h); its own 7 bodies are unchanged and still match |
| 0x005239C0 | thin row; self unchanged (PDB); body on the headers matched on the first compile |
| 0x005252B0 | thin row; self -> PDB private reference form (BEH51's respell); source shape from FableWin.exe's debug body (FableWin 0x01D31E70): GetClassList, the VC6 for-scope loop `if (false) {} else for` (FableWin `xor eax,eax ; je ; jmp`, GOTCHAS hand3c), the FableWin-only flag accessors, IS_THING_ALIVE(pthing). With a plain `for`, VC7.1 expands the toDelete push_back in place (365 v 312) |
| 0x00525CD0 | thin row; self CLongVector -> PDB; BEH51's port, now on the real SaveThings |
| 0x00525D90 | thin row (was this body plus an include of 0x00525CD0) |
| 0x005271B0 | BEH52's helper form, unchanged (`??_9@$BKM@AE`) |
| 0x004FEEC0 | BEH52's row, unchanged (binds the PDB OnLevelsUnload) |
| 0x0044B120 0x00523B40 0x00522160 0x00521EB0 0x00522880 0x00522600 0x00528090 0x00528040 0x0052B6A0 | owner includers, source unchanged; each test gains an 8-line alternatename block (`beh53_not_called` / `beh53_unused_data`) for the owner's new outside callees, which those tests never run. Without it the tests LINK_FAIL. The owner's own test gets the same block |

Retail lengths: the oracle (oracle_from_exe) gives 312 for 0x005252B0 and 179 for 0x00525CD0. The 310 / 177 in older notes were short.

## Headers (`HEADERS/`, add-only, declarations or inline bodies only)
- engine/CThingManager.h: BEH51's `_LEVELSUNLOAD` (R51-B) plus the new `_RUNTIMESAVEENTITIES` (RuntimeSaveEntities, Ego_r + FableWin).
- engine/NThingManager_CEntityRuntimePersistence.h: `_SETLEVELSCRIPT` (SetLevelPersistentScript, Ego_r + FableWin).
- engine/CThing.h: `_LEVELUNLOADFLAGS` (IsDeletedOnOwnerLevelOutOfScope QBE and IsPersistOnUnloadWhenInLimbo QAE). Both are FableWin, one
  PDB, and sit at FableWin 0x01D32230 / 0x01D32270, right after SaveThings in thing_manager.obj.
- engine/CClassFactory.h: `_GETCLASSLIST` (protected GetClassList; FableWin, one PDB, called at FableWin 0x01D31EAD).
- engine/CQuestManager.h: `_ONDEACTIVATEENTITY` (OnDeactivateEntity, Ego_r + FableWin; `private:` restored after it).

hdrcheck2 (`logs/hdrcheck2.txt`): default and every pre-existing macro `=same`. Only the new `_LEVELSUNLOAD`, `_RUNTIMESAVEENTITIES` and
`_SETLEVELSCRIPT` read DIFF on their own (the R51-B case). Includer proof: 5500 includers, 5499 SAME / 1 DIFF / 0 ERR. The one DIFF is the
`__FILE__` string of a dead-arm ASSERT (overlay path v worktree path), so it reads SAME at landing (`logs/incproof_summary.txt`).
CQuestManager.h, CClassFactory.h and NThingManager_CEntityRuntimePersistence.h are outside DEF45's set (DEF44's set: the def headers,
CTCInventory*, CCategory.h, stlport/, fable_algorithm.h).

## Gates
- Grade (`logs/vland_strict.log`, strict headers + strict leaf, gradeaid overlay = this run's HEADERS + rows/00523cf0.cpp at the include
  path, cmp-equal): all 16 rows MATCH / RELOCATION_MATCH + PASS, except 0x004FEEC0. It reads HEADER_POLICY strict as at HEAD (R51-C) and
  RELOCATION_MATCH + PASS with strict leaf (`logs/vland_nonstrict_004feec0.log`). No RELOC_IDENTITY. The four includers outside rows.txt
  (0x0049B180, 0x00523860, 0x00528140, 0x00527FC0) regrade RELOCATION_MATCH + PASS on their unchanged tests
  (`logs/includers_outside_run.txt`).
- pk_all v HEAD (`PK_post.tsv`, `evidence/pk_head.tsv`):
  - Every stand-in NEQ retires: SavePersistentState, the CThingVector SaveThings, R37-4's OnLevelsUnload copy, and 0x005239C0's saver
    copies.
  - Every new strong copy is EQ: 0x005239C0 / 0x005252B0 / 0x00525CD0 / 0x00525D90.
  - The new pick-any copies are EQ: push_back 0x00436C80, IS_THING_ALIVE 0x0040DCE0, for_each/binder2nd 0x00528720, `??_9@$BKM@AE`, the
    vector<long> copies.
  - The only NEQ copies left are the owner unit's 3 HEAD pick-any NEQs (`_Rb_global` increment/decrement, `vector<CCharString>::clear`),
    which the 4 new thin rows gain byte-identical (`evidence/symeq_gained.txt`, R50-4; DEBT.tsv records them as the owner's HEAD debt).
  - The four outside includers are unchanged (`evidence/pk_includers_outside_run.tsv`).
- vtgate2 (`logs/vtgate2.txt` v `evidence/vtgate2_head.txt`): no new BAD content. The only BAD is the owner's HEAD `??_7CCompressorZlib@@6B@`
  slot 7 (a `CCompressorZlib_Retail` Decompress spelling in the slot table), which the 4 new thin rows now also emit (RULINGS_NEEDED).
- Relocation symbols (`logs/relocs.txt`): RuntimeSaveEntities and the PDB SaveThings are NOBIND until this run's replace lines apply;
  everything else is bound or a CRT / literal.
- Callers (`evidence/callers_scan.tsv`): every E8/E9 site of 0x005239C0 / 0x005252B0 / 0x00525CD0 / 0x005271B0 / 0x00525D90 is in this
  run, except 0x004FEE55 (0x004FEDE0 -> OnLevelUnload, self not respelt). No imm32 pointer to any of them.
- Link (`logs/linkt.txt`, VC7.1 link.exe 3077): one object of the unit + 0x004FEEC0 + 0x005271B0 links clean, for each of the 5 unit
  objects. At HEAD the 7 objects fail (owner + 0x005239C0: LNK2005 SaveEntitiesBinary / SaveEntitiesToScript, the old stand-ins), and this
  run retires that. Two thin rows of the unit linked together give LNK2005 by construction (GOTCHAS 528; HEAD's owner + 0x00521EB0 gives the
  same). `head_52b0_5cd0` was clean because they were separate TUs (RULINGS_NEEDED).
- Tracker (`logs/trksim2.txt`): EXPECTED_MOVES.tsv, 4 moves; multi-target symbols 22 before, 22 after, none new.
- land_check pre: stock (shim stripped) stops at exactly `holds: no claim line starts with 'BEH53'`. The no-claim copy with
  T3PORT="005239c0:nf306 00525cd0:nf310 00521eb0:nf311 00522600:nf420" PASSes (`logs/land_check_pre_noclaim.log`).

## Tables
- TABLE_CHANGES.tsv: BEH51 / BEH52's three uLU lines (unchanged) plus `replace SavePersistentState -> RuntimeSaveEntities` (005239c0,
  witness 005252b0).
- HAND_TABLE_CHANGES.tsv: `rewitness ??1CMemoryDataOutputStream@@QAE@XZ 00996b30 -> 006f92a0`. 0x005239C0 no longer emits that made-up
  spelling, but 0x006F92A0 / 0x004FBDE0 / 0x009B08C0 still reference it (compiled at HEAD), so the line stays and needs a witness outside
  the run.
- relabel.tsv: BEH52's (005271b0).
- T3_PULL.tsv, 4 lines:
  - nf310 0x00525CD0 (BEH52's);
  - nf306 0x005239C0 (its SavePersistentState stand-in is gone);
  - nf311 0x00521EB0 and nf420 0x00522600: stale at HEAD. Both rows are already 3-line thin rows of the ported owner and their relocations
    are all PDB / bound (`logs/relocs.txt`). They hold only because the test-only includers are in rows.txt.

## Landing
Land as one run, before anything else touches thing_manager.obj. land_scripted writes every row before grading, so the thin rows find the
new owner. Pull the 4 T3_PULL lines verbatim before pre. Apply the HAND rewitness line. uLU (landing beh52 `held_uLU/`) is superseded:
retire it.
