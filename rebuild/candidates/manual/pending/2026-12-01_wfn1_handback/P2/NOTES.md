# WN1B notes (wfn1 POOL_2, 2026-12-01)

Tree: FullDecomp 30019ffb4f plus the wfh1 landing that finished during the session. No landing marker was present at any base, orig
copy, lock or compile. The early probes ran on the tree before that landing; every gate below was rerun after it, on one tree:
- tracker base `base2` and the W2 dry run used the same inputs (tracker/base2_inputs.md5 = tracker/W2_inputs.md5: reloc_bindings.tsv
  09e662bf..., self_symbols.tsv 54074f0a..., build_candidates.ps1 c4742b77...). md5sum -c of both still reads OK at hand-back.
- `orig/` re-derived from the repo with recheck.py at hand-back: source and test equal for 11 of 11 rows, and head/payload.json equal as well (batches/W2/evidence/orig_recheck.txt).
One run dir: `batches/W2` (11 rows, 6 units).

## Verdicts: 15 of 15 pool rows (VERDICTS.tsv): ported 6, held 6, header_lane 3, not_naming 0
- ported 6: 0x006116E0, 0x005B5CF8, 0x0055C5B0, 0x0052C8B0, 0x0055C600, 0x005299C0. W2 also carries 5 census co-binders (not pool rows):
  0x005B62FE and 0x005BC6B3 (unit 005b5cf8), and 0x00529B00 / 0x007031C0 / 0x00837C70 (unit 005299c0).
- held 6: 0x00523790 (co-binder 0x00523910 needs a CArray port), 0x005CBCEA (co-binder 0x005BEC92 held by RHP18-4), 0x005850DF
  (it needs a stand-in-to-long cast, RWN1B-2), 0x00555CF0 (RHP18-4: leaf-referenced NEQ list copies), 0x0059C983 (DIFFER without
  CDefPointer.h), 0x00557000 (R499-2: GetAssignedInputsPassive is bound only under stand-ins).
- header_lane 3: 0x0055C510 (R523-1), 0x0055DDF0 (identity OpenPhotojournalCapture; overlay probe RELOCATION_MATCH), 0x005D8E20 (friend
  declaration).

## The "one binder" screen was not complete
In the table, each target had one binder line. The old-spelling census (HEAD objects of every landed source that names the old
identifier, read with `nf.py xr`; evidence/census/xr_*.tsv) found untabled emitters (R495-2) for four of the targets:
- 0x005D9630: 0x005B62FE and 0x005BC6B3. They joined unit 005b5cf8 and closed it.
- 0x005296B0: 0x00529B00, 0x007031C0 and 0x00837C70. They joined unit 005299c0 and closed it.
- 0x005D97F0: 0x005BEC92, held by RHP18-4, so 0x005CBCEA is held.
- 0x0052C6A0: 0x005237F0 and 0x00523910 (the latter is not a rename), so 0x00523790 is held.
Every census emitter was read at the target's address. The other free `IsAugmentation` users bind 0x005D9870, not 0x005D97F0.

## Gates run on every W2 row (HEAD v new, same tree)
- runpair (vland --recheck-landed) RELOCATION_MATCH PASS 11/11 on both sides.
- Leaf raw-equal with equal relocation offsets 11/11, and `.drectve` equal 11/11.
- Object proof (nf.py proof, evidence/objgate_W2.txt): ALL_EQ on 8 rows under the callee rename. It reads NOT_EQ on 0x005299C0 /
  0x007031C0 / 0x00837C70 only because nf.py pairs the two renames in sorted order, and here the alphabetical orders cross
  (??0CThing@J -> ??0CThingGameObject@K, ??0CThingGameObject@J -> ??0CThingPhysical@K). Under the explicit map, ??0CThing@@QAE@J@Z ->
  ??0CThingPhysical@@QAE@K@Z and ??0CThingGameObject@@QAE@J@Z -> @K@Z (tools/proofmap.py, evidence/objgate_W2_map.txt), all three read
  ALL_EQ: bytes, flags, relocations, DEF and UND sets. The negative control, the mispaired map, reads NOT_EQ. The second rename is a
  DEFINED inline COMDAT, so these rows are not rename-only under R521-1. They took the full gates.
- Defined / undefined diffs: each row changes exactly the callee pair. Three of the four ctor rows also respell the inline CThingGameObject
  COMDAT: in 0x005299C0 / 0x007031C0 / 0x00837C70, ??0CThingGameObject@@QAE@J@Z -> @K@Z (FableWin.pdb, NOADDR pick-any, leafref n /
  reach n). 0x00529B00 has only the base rename. The ??_7 / ??_G definer sets are equal (VTDEF_EQUAL) on all rows.
- pk_all --leaf: no new NEQ. The four ctor rows keep HEAD's reach-n NEQ ??1CThingGameObject (0x00838A00), which is debt.
- Strict r449d: identical HEAD v new (0x005BC6B3 / 0x0052C8B0 RELOCATION_MATCH, the rest HEADER_POLICY both sides; pk run on them).
- name_gate: every row improves (e.g. 16 -> 14). The four ctor rows trade HEAD's SHARED_HEADER_AVAILABLE CThing line for
  CThingPhysical: like for like (R505-2).
- laymove r3: 36 lines, all with numeric offsets. 34 read SAME_OFFSET.
  - The 2 DIFF lines are 0x0055C600's sizeof pair, CSprite / CMouseCursor 1 -> 388. NF531-2 covers them: NUISystem_CSprite.h is a full
    view with FABLE_STATIC_ASSERT(sizeof == 0x184), and the body touches no member and uses no sizeof, new or array.
- witness501s slots_obj + derive on the four ctor objects: slot pairs identical HEAD v new (evidence/slots_*_PAIRS.tsv; slot 0 stand-ins
  are HEAD debt).
- Definer link: the expected count was stated first (evidence/link_W2_expected.txt): HEAD 0, new 1 = the planted 0x0052C8B0 copy only,
  with 0x0083D460's object in both sets. Result: HEAD 0, new 1 = the plant.
- New-spelling census (R508-1/2): each new callee spelling is UND in its row and is the target's tracker SELF. The one new DEFINED
  spelling, ??0CThingGameObject@@QAE@K@Z (inline COMDAT, pick-any), is defined by only one other landed row source, 0x0083D460. That
  object was in both definer-link sets: 0 new duplicates.
- Callee pairs: differential (evidence/callee/*_diff.txt, one pair per row) and absolute (calleeabs; every new pair is the target's SELF).
- Table: every line the rows witness was re-derived (evidence/rederive_W2.tsv), giving 5 deletes and 1 replace.
  - The deletes are for pairs whose PDB spelling is already tabled under another witness (NF517 duplicate key).
  - The replace is 0x0052F1B0's untabled self.
  - apply_table --dry: 0 misses, multi-target 21 -> 21.
  - HAND_TABLE_CHANGES is empty: no old spelling is still emitted at its target after the unit.
- Tracker dry run vs the same-tree base: exactly the 6 stated moves, all split_fixable -> agree_pdb (0x0060EEB0, 0x005D9630, 0x0041AB00,
  0x0052F1B0, 0x0041A850, 0x005296B0). That is agree_pdb 32,730 -> 32,736, 0 new splits, and no unit row's own status changes
  (tracker/trkdiff_W2.txt).
- Includers: no landed source or test includes any W2 row's file.
- Hash-keyed lists: no W2 row has a datum_witnesses / einit line.
- T3: 14 T3 lines name a unit row or a relocation target (T3_PULL.tsv, column 2 verbatim).
  - 6 are `close`: the targets that close.
  - The rest are pull_and_restore.

## For the coordinator
- **Unit 005299c0 (4 of the 11 ready rows: 0x005299C0, 0x00529B00, 0x007031C0, 0x00837C70) lands only if RWN1B-1 is accepted.**
  - The row-local base model already had its vptr in HEAD. The rename adds no vfptr. CThingPhysical has an engine header, so R520-2
    applies on its face. The stated reason: CThingVillage.h, CThingSwitch.h and CThingObject.h declare no constructor.
  - CThingTrackNode.h does have a declaration-only opt-in for 0x00837C70. A header port of that row was not probed.
  - Fallback: pull the unit. That leaves 7 rows and 5 moves (agree_pdb 32,730 -> 32,735). The ??0CThing@@QAE@J@Z / 005296b0 delete
    is dropped, and T3 nf374 line 2955 goes back to pull_and_restore.
  - The fallback is stated, not dry-run (the tracker trees are cleaned). The other units are independent.
- Tests: all HEAD tests are self-contained copies and unchanged (PASS on both sides); no tests/ files.
- Leaf lines were added or completed on 0x0052C8B0, 0x0055C600, 0x005299C0, 0x00529B00, 0x007031C0, 0x00837C70, 0x005BC6B3 and
  0x005B5CF8, each equal to the tracker self, so RESULTS old = new and no self moves.
- 0x005BC6B3's self is the stand-in CTCInventoryBase_Retail (split_fixable on its own). That is HEAD debt and unchanged.
- Locks: every lock WN1B took is released (LOCKS.txt). That covers the 11 W2 rows, the census rows 0x005237F0 / 0x00523910 (never
  edited) and the held rows 0x005850DF / 0x00555CF0 / 0x00523790 / 0x005CBCEA / 0x005BEC92. A scan of nflocks finds no lock owned by
  WN1B.
- work/ is cleaned (clean.py): no objects, oracle.tsv or tracker record dumps remain anywhere in the folder, and no file is over 300 KB.
