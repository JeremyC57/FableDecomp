# Unit hp37_u2 = unit 00905fd0 (RHP34-3, HP36 item 2 regraded by HP37 at HEAD 9e5f3ba28b)

Rows (9): 0x00905FD0 (self -> FableWin `?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z`, one PDB), the four
OnCreate callers 0x00909BA0 / 0x009064B0 / 0x00908A20 / 0x00908B50, and the four ctor selves 0x008BFC40 / 0x008BFCA0 / 0x008BFD00 /
0x008BFD60 (-> FableWin + Ego_r `(CThingCreatureBase&, CThingCreatureBase&)`). Drafts are HP36's rows/f2, unchanged; orig/ and
head/payload.json taken at 2d04a754c2 and re-checked equal at 9e5f3ba28b (fresh recheck payload equal, orig cmp-equal).

**No header hunk.** The declaration-only Reset opt-in RHP34-3 asks for already exists in the repo: engine/CCountedPointer.h
`FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL` (line 315: `void Reset(T* data);` only). So equiv / includers / pin_asserts: not applicable.

Gates (evidence/):
- vland HEAD v new (repo vland.py, --recheck-landed): non-strict RELOCATION_MATCH 9/9 both sides; strict: 0x00905FD0 RELOCATION_MATCH both,
  the other 8 HEADER_POLICY both, SHARED_HEADER_AVAILABLE warns not worse (OnCreate rows -1 each: CCountedPointer; ctor rows 3 = 3).
- objcmp: leaf raw-equal on all 9 (103 / 269 / 382 / 297 / 296 / 55 x4); only the intended symbol changes (objcmp/).
- .drectve EQUAL 9/9. Every `// Leaf:` is defined by its new object (leaf_vt7.txt). `??_7` sets identical HEAD v new (vt7.txt, llvm-nm;
  departure as HP35 r1: no RHP10-7 probe compile, since no row gains or loses a `??_7`); vftable slot relocations identical HEAD v new
  (table/pairs_diff.txt `vftables_equal True`).
- pk (land_check's command: --tsv --merge-anon --fold-eg --leaf=<self>): no NEQ in any new object. Gained copies: ReleaseData EQ 0x0085A640,
  ??1 CCountedPointer<CCombatActionBase> EQ 0x0085A890, the rest NOADDR leaf=n reach=n (CCPPointerInfo ctor, CCountedPointer / CCombatAction
  ctor + CCombatAction dtor, the 0x009068A0 family's). HEAD's NEQ `??1CCountedPointer@@QAE@XZ` (0x0048C5C0, reach n) is gone.
- Reset emitters (RHP34-3 condition): census by llvm-nm of 30 HEAD objects (census/census_objects_nm.txt): exactly the nine landed
  OnCreate emitters define the PDB Reset; each reads EQ at 0x00905FD0 with `--addrs` (census/reset_emitters.txt).
- Definer link (EXPECT.txt stated first): set 0 / set 1 one duplicate each (HEAD's PushAction pair 0x008B0B60 / 0x008B0B10), added 0;
  control +1 exactly `??0CCreatureAction_StrafeBackward@@QAE@AAVCThingCreatureBase@@0@Z`.
- name_gate (S sandboxed): 0x00905FD0 FAIL(3) -> PASS; every other row fewer failures (ng/SUMMARY.txt).
- Layout (R484-1; laymove548 is lost: tools/laymove_hp37.py is a re-implementation with the same spec / output columns, a DEPARTURE;
  its control reproduces HP36's saved `00a00940 C f4 4 -> CGraphicBankStateBlock State 4 SAME_OFFSET` and reads DIFF on two planted wrong
  pairs, layout/LAYMOVE_ctl.tsv): 35 pairs SAME_OFFSET, incl. sizeof pairs 8 = 8 (CCountedPointer view v CCombatAction /
  CCountedPointer<T>) and 12 = 12 (SCountBlock v CCPPointerInfo, asserted 0xc in the header). NF531-2 bars a `sizeof` dependence; the moved
  classes are used by value (the stack local) and through `new` (the count block): see RULINGS_NEEDED RHP37-1.
- Table (table/): differential: only the intended callee spellings change; absolute: witness501s control on HEAD reproduces all 8
  lines the rows witness; derive on new: 2 missing (the DiagonalStrafeBL / BR PDB ctor pairs) = the two `replace` lines. TABLE_CHANGES: 3
  delete + 2 replace; HAND_TABLE_CHANGES: 1 rewitness (AddAction stand-in -> 0x008B0B10 still emitted by 0x00908C80 / 0x00909070 /
  0x009091D0 / 0x00909520, table/rewitness_00908c80.txt). apply_table --dry: misses 0, multi-target 21 = 21 (apply_table_dry.txt).
  The 27 slot `add` lines derive lists are HEAD debt unchanged by the unit (slots identical HEAD v new): not added.
- Census of dropped spellings (census/): Reset_00905fd0, CCountedPointer_0085a5a0::Reset, the four AAVCThing / PAV ctor spellings: only
  in the unit's own HEAD sources / self-contained tests. The AddAction stand-in is still emitted elsewhere (kept, rewitnessed).
- Hash-keyed lists: 0 lines (hashlists.txt).
- Tracker (own sandbox base = the coordinator's lhp36 base, 0 diffs): exactly the stated moves: 0x008BFC40 / 0x008BFCA0 split_unknown ->
  agree_pdb; narrowings 0x00905FD0 6 -> 4, 0x008BFD00 4 -> 2, 0x008BFD60 5 -> 3; agree_pdb 32,648 -> 32,650; 0 NEW_SPLIT (trkdiff.txt).
- T3: T3_PULL.tsv (1 close nf295 line 348; 5 pull_and_restore).
- Locks: taken at 2d04a754c2 (marker absent), released at hand-back.
