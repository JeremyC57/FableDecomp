# runs/showwarning (agent DEF2, resubmitted by agent DEF3 2026-12-06): 0x0059DABB respelt to CTCInventoryTrade::ShowWarningIfNeeded (NAME_FIXES PRIORITY def5)

land_scripted run dir, 1 row, worktree 4ee81c6689. One add-only header opt-in (HEADERS.txt: engine/CTCInventoryTrade.h
FABLE_RETAIL_CTCINVENTORYTRADE_SHOWWARNINGIFNEEDED, the declaration).
- **0x0059DABB:** HEAD defined ?ShowWarningIfNeeded@CTCInventoryTrade@NInventory@@QAEXXZ (made-up namespace) on row-local CThing / CTCInventory /
  CPlayerGui / CTBaseSingletonNoDefaultAlloc / CDisplayEngine_Retail models (strict HEADER_POLICY). Ported onto CTCInventoryTrade.h (retail branch:
  WarningNeeded +0x178, TrophyUseNeeded +0x17C), CThing.h (GetTC expanded with the out-of-line bitset::test 0x00410DE0 and LowerBound 0x0040F020,
  PeekComponent 0x004C7A70), CTCInventory.h (slot 33 OnItemSelected(long, bool&), FABLE_RETAIL_CTCINVENTORY_ITEMSELECTED), CMainGameComponent.h
  (PeekCutSceneMainFont +0x1614C), CPlayerGui.h / CSubtitleRenderer.h (SetText(const CFontBank&, const CCharString&, ...) 0x00492ED1). First
  compile matched (65 instructions, gen/cmpfn.sh).
- **Name:** Ego_r.pdb 0x00609C4D / FableWin.pdb 0x0231C570 ?ShowWarningIfNeeded@CTCInventoryTrade@@QAEXXZ. No landed binder of either spelling;
  the only caller 0x0062B3F0 is authored in batches/b1 (BEST AFTER this run).
- **Grades (vland --recheck-landed):** HEAD strict HEADER_POLICY -> new ns / strict RELOCATION_MATCH PASS, 0 WARN.
- **Table:** TABLE_CHANGES deletes HEAD's ?GetDisplayEngine@CThing@@QAEPAUCDisplayEngine_Retail@@XZ 0x004C7A70 (only emitter); the row binds the
  landed ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (witness 0x00728000). The string literal ??_C@_0CC@PBKHBOHH@TEXT_GUI_SHOP_WEAPON_HELD_WARNIN@
  (0x01252FF4) is unchanged from HEAD and, like most literals, not in the table.
- **pk_all:** two NEQ pick-any copies, both byte-identical (objdump -dr md5, probe/f304) to the copies the landed same-TU sibling
  CTCInventoryTrade::CloseInventory 0x0059F304's object carries, so neither is new to the link: LowerBound 0x0040F020 (`leafref y`; the header's
  same-TU noinline body, EXTRA_RULES chunk 422; HEAD's object has the same NEQ copy, lc/showwarning/pk_head_0059dabb.tsv) and HasTC 0x004118C0
  (reach n; HEAD: none). The size pragmas stay before the includes (HEAD's and 0x0059F304's placement, not F519-3): after the includes HasTC
  compiled as a different 8-byte /O2 copy. RN-W2B-1 holds a leaf-referenced NEQ even when HEAD has it: RULINGS_NEEDED RN-DEF2-3.
- **.drectve** equal to HEAD; strong definer: the leaf only. **Test:** unchanged (HEAD's self-contained test). **Catalog:** unchanged.

## DEF3 resubmission (worktree e7ac4d786b): RN-DEF2-3 answered
- The leaf-referenced NEQ LowerBound 0x0040F020 copy (64 v 60 bytes: the /Os instance of the header's noinline body) is gone: the row now defines
  `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` and includes engine/CVectorMap.h after its defines and BEFORE the size pragmas, so
  the CVectorMap<ETCInterfaceType, CTCBase*> instance compiles /O2 (EQ, 60 bytes); everything else stays after the pragmas, so HasTC is unchanged.
  That is the form of the landed same-TU 0x005ACEDA (ConstructActualInventoryPC). The first try (the block above the defines) pulled bitset in
  before FABLE_RETAIL_STLP_BITSET_TEST_DECL and added a leaf-referenced NEQ bitset::test 0x00410DE0 copy; moved after the defines it is gone.
- The same fix goes into the landed sibling 0x0059F304 (and 0x0059E2C7 / 0x00587847 / 0x00589D30) through runs/gps_pass22, whose HEAD objects carry
  the same NEQ LowerBound copy. Their HasTC copy is byte-identical to this row's (objdump -dr md5).
- pk_all now: HasTC 0x004118C0 NEQ reach n (the only NEQ; leafref n), LowerBound EQ. Strict RELOCATION_MATCH PASS, 0 WARN; .drectve EQUAL to HEAD;
  strong definer the leaf only; land_check pre PASS (evidence/land_check_pre.md); apply_table --dry on the repo root misses 0, 22 -> 22.
- Tracker: measured on top of gps_pass22 in the sandbox (base 33,373): this run adds exactly the one EXPECTED_MOVES line.

## DEF4 resubmission (2026-12-06, worktree dc8e58e686): the HasTC hold answered with the RN-DEF6-1 / RN-DEF3-4 proof
- Source unchanged from DEF3's (rows/0059dabb.cpp). Regraded: HEAD ns RELOCATION_MATCH / strict HEADER_POLICY -> new ns and strict RELOCATION_MATCH PASS.
- **pk HEAD v new (evidence/pk_head_ / pk_new_0059dabb.tsv):** HEAD 1 NEQ (LowerBound 0x0040F020, leaf-referenced) -> new 1 NEQ, leaf-referenced 0:
  the gained pick-any `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` at 0x004118C0 (12 v 58 bytes, reach n, the /Os `add ecx,20h ; jmp bitset::test`).
- **It is not new to the link (evidence/hastc_identity.txt):** recompiled on dc8e58e686, the landed objects of 0x0059F304 CTCInventoryTrade::CloseInventory
  and 0x00587847 CTCInventory::ClosePCInventory carry the same COMDAT, byte-identical with relocations (objdump -dr sha1 65f301705442 in all three);
  DEF3's gps_pass22 evidence lists the same 12-byte copy in 0x00589D30 / 0x0059E2C7 too (four landed objects). The landed-model comparison in the
  backout note was 0x005ACEDA (a 56-byte /O2 copy, another TU); the same-TU siblings already carry this one.
- **Tried and dropped:** `FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27` (HasTC declaration only) changes the leaf: GetTC<CTCInventory> then calls
  HasTC out of line (DIFFER 198 v 199). `FABLE_RETAIL_CTHING_HASTC_FORCEINLINE` leaves the leaf RELOCATION_MATCH but VC7.1 still emits the same
  unreferenced 12-byte copy (no relocation in the object names it), so no form removes it; the run keeps DEF3's source.
- Table: TABLE_CHANGES re-checked (only 0x0059DABB declares the CDisplayEngine_Retail stand-in GetDisplayEngine; apply in sandbox: delete 1, misses 0,
  multi-target 22 -> 22). Tracker: exactly EXPECTED_MOVES (1 move). engine/CTCInventoryTrade.h: repo 698a071f5a = worktree, headers/ = HEAD + the opt-in;
  hdrcheck2 default=same, every pre-existing macro =same.
- batches/b1 (0x0062B3F0) regraded BEST AFTER this run: RELOCATION_MATCH PASS strict, 0 WARN, pk 0 NEQ.
