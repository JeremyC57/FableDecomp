# Plan 3 kit N1_E1FIX: the two implicit destructors N1_E1C left with no definer are defined again

Staged and gated; nothing is landed. PLAN3 N1 round 10, the coordinator's urgent fix ahead of work item 2. It ran on the mixed route the
advisor approved:
- **Route A for BalverineCornered.** The ctor unit is ported onto the shared header and emits the destructor.
- **Fallback B for WanderAroundShops.** The pre-N1_E1C TU of 0x009000F2 is restored.

## What broke
The census at be1e7e2ca5 found two rows that went from RELOCATION_MATCH to DIFFER(52v27), with the leaf not graded:
- 0x0090010E `??1CAIStateGroup_WanderAroundShops@@UAE@XZ`;
- 0x00900533 `??1CAIStateGroup_BalverineCornered@@UAE@XZ`.

The chain of cause:
- **Old lowercase includes.** Both rows are thin rows that included the 0x009000F2 / 0x00900517 sources by their old lowercase names.
- **N1_E1C renamed those files.** It also made them thin rows of the ctor units 0x009000BC / 0x009004E0.
- **The lane resolved the old names.** It resolves include names case-insensitively, so the two dependents compiled the ctor units.
- **The ctor units do not define the destructor.** Their local models declare it out of line, so they only reference the `??1`. The
  pre-N1_E1C TUs were its only definers.

| row | grade at HEAD (census be1e7e2ca5) | grade after this kit (step 4 regrade) |
|---|---|---|
| 0x0090010E | DIFFER(52v27), LEAF_NOT_GRADED | RELOCATION_MATCH, test PASS |
| 0x00900533 | DIFFER(52v27), LEAF_NOT_GRADED | RELOCATION_MATCH, test PASS |

## Rows (5 owners, all landed rows changed in place)
| row | route | change |
|---|---|---|
| 0x009004E0 `??0CAIStateGroup_BalverineCornered@@QAE@XZ` | A | row-local model -> the shared header (details below); leaf LEAFEQ to HEAD (51 B) |
| 0x00900517 `??_GCAIStateGroup_BalverineCornered@@UAEPAXI@Z` | A | file unchanged; still an Option S thin row of 0x009004E0, so its object changes; LEAFEQ to HEAD (28 B) |
| 0x00900533 `??1CAIStateGroup_BalverineCornered@@UAE@XZ` | A | Option S thin row of 0x009004E0 by its exact-case name; catalog CompilerFlags `/O2 /Oy /W3 /Os` (the parent's); regrade RELOCATION_MATCH |
| 0x009000F2 | B | the pre-N1_E1C text (`b7a294abd6^`) restored into the current exact-case file; self back to the stand-in `?CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor@@YIPAXPAXHI@Z`; LEAFEQ PASS against HEAD's `??_G` leaf (28 B, the reverse of N1_E1C's own LEAFEQ line) |
| 0x0090010E `??1CAIStateGroup_WanderAroundShops@@UAE@XZ` | B | Option S thin row of 0x009000F2 by its exact-case name; catalog CompilerFlags `/O2 /Oy /W3 /Os`; regrade RELOCATION_MATCH |

- **Route A for 0x009004E0.** The row moves to engine/CAIStateGroup_BalverineCornered.h with the existing opt-ins:
  - FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED;
  - _ALLOC_DECLS, which declares the ctor;
  - _RTTI_DECLS (below).

  The destructor is implicit, as both PDBs flag it. The unit emits `??_G` (EQ at 0x00900517) and `??1` (EQ at 0x00900533) pick-any.
- **The restored 0x009000F2 TU.** The only difference from the pre-N1_E1C text is that `#pragma optimize("s", on)` gives way to the
  catalog `/Os`, which N1_E1C set and which CATALOG_EDITS cannot remove. The leaf and the `??1` are comdat_cmp IDENTICAL to the pre-N1_E1C
  object. The TU emits no `??_7` and no template `??_G` (probe).
- **0x009000BC is left at HEAD.**
- **Includer grep.** No landed source or test includes any of the 5 files under another spelling (case-insensitive grep), apart from the
  two exact-case thin-row includes above.
- **Tests.** All five are unchanged, self-contained, and PASS.

## Why Route A does not close for WanderAroundShops (FINDINGS N1_E1FIX-1)
- **Route A compiled EQ.** Ported onto engine/CAIStateGroup_WanderAroundShops.h, 0x009000BC compiles ??0 / ??_G / ??1 EQ.
  - ??0 and ??_G are LEAFEQ PASS against HEAD.
  - ??1 is EQ at 0x0090010E.
  - Its 14-slot vftable reads one BAD slot: slot 4 0x009000EF, a stand-in self, T3 nf324.
- **But step 5 stopped on one copy.**
  - The unit's /Os `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` is 28 B and ends `pop ecx`. It is reached through slot 0 of vftable
    0x01238C6C, which the ctor stores.
  - Retail 0x004A9710 is the 30 B /O2 body ending `add esp,4`. The landed row 0x004A9710 (default flags) grades RELOCATION_MATCH there.
  - The tables name that address `??_E?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` (witness 0x004B4590).
  - An `addr:` booking grades NEQ, and an `emitter:` booking clears only unreached copies.
- **HEAD already had a NEQ copy.** At HEAD the 0x009000BC local model emits a reached copy that is NEQ too: 34 B, with a vptr store and 3
  relocations. Step 5 does not count it, because it is unchanged HEAD debt. So any edit of the unit that changes the copy triggers the stop,
  not the header port as such.
- **Interim rule.** Per the coordinator's interim rule there is no booking, and one T3 line is added: T3_ADD `n1_e1fix 0x009000F2`,
  "reached pick-any copy differs from its retail home by optimisation mode".

## The Balverine booking and the RTTI_DECLS opt-in
- **NOHOME_BOOK.tsv:** `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z addr:004d6915`.
  - It is slot 0 of vftable 0x0123E7D8, which the 0x009004E0 ctor stores, so the leaf reaches it.
  - The unit's /Os copy grades EQ at 0x004D6915. The landed home row 0x004D6915 is itself /Os through its pragma.
  - **Two spellings (NF424).** reloc_bindings names the address with the vftable-slot alias
    `??_E?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` (witness 0x004D8896). The landed row's leaf, and this booking, use the
    scalar `??_G`, whose body is scalar (`test byte ptr [esp+8],1`).
  - The tracker reads one spelling there before and after (the dry run and step 8: 0x004D6915 agree_pdb, no spelling gained).
  - No landed row at 0x004D6915 carries a `??_E` self, so no T3 line is needed.
- **FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED_RTTI_DECLS** is an existing NF319 opt-in; the header is not staged.
  - It declares slot 8 `?GetStateGroupType@CAIStateGroup_BalverineCornered@@MBE?AW4EAIStateGroupType@@XZ` at 0x00900513. The sources
    for that name are FableWin.pdb (fablewin_obj_functions.tsv, 1 line) and the landed self of 0x00900513 (MATCH, same spelling). Ego_r and
    Ego_d do not list it, so the name is one-PDB plus the landed self.
  - **The ??1 does not need it, but the kit does.** Without it the unit's table binds `?GetStateGroupType@CAIStateGroupBase@@UBE...` at
    0x00900513. vtgate2 then reads BAD, and 0x00900513 would gain a second spelling, which step 8 rejects.
  - The only other landed includer that defines it is 0x00900513's own row.
  - The header text is unchanged, so every other includer compiles unchanged (no 4b set: no staged header).
- **vtgate2: 3 objects with a vftable** (0x009004E0, 0x00900517, 0x00900533), **all GATE2 OK.**
  - The HEAD object of 0x009004E0 read BAD: a 1-slot table, RETAIL_LONGER, RTTI_SLOTS.
  - The restored 0x009000F2 TU and 0x0090010E define no vftable.

## Tables
- **self_symbols.tsv.**
  - 4 replaced in place: 0x009000F2 goes back to the stand-in line pre-N1_E1C carried, `` `scalar_deleting_destructor' ``; the other three
    are the same spelling.
  - 1 added: 0x009004E0.
  - Step 3c: 1,027 -> 1,027.
- **reloc_bindings.tsv: unchanged.**
  - N1_E1C's `??_GCAIStateGroup_WanderAroundShops@@UAEPAXI@Z 009000f2 009000bc` stays true. 0x009000BC's unchanged object stores the vftable
    and emits that copy. RESIDUAL_OK records it.
  - The `??1` rewitness also stays true.
  - Multi-target: 44 -> 44.
- **nohome_copies.tsv:** the one booking above.
- **Catalog:** CompilerFlags for 0x0090010E and 0x00900533 (absent -> `/O2 /Oy /W3 /Os`), with matching `// Flags: /Os` lines.
- **Kept from N1_E1C:** the manifest and oracle name edits (`` `scalar deleting destructor' ``, cosmetic and correct).
- **PK_DEBT.tsv: not needed.** Step 5 did not stop on the restored TU's copies. Its copies of `??1?$CIntelligentPointer@VCThing@@@@UAE@XZ`
  are listed as changed debt, unreached and not stopping.

## Tracker: 1 move == EXPECTED_MOVES
| address | from | to | why |
|---|---|---|---|
| 0x009000F2 | agree_pdb | split_fixable | the self is the stand-in again, while 0x009000BC still binds the PDB `??_G` there |

- N1_E1C had moved it rtti_identified -> agree_pdb. The reversal lands on split_fixable, not rtti_identified, because N1_E1C's table line
  remains.
- No other address moves or gains a spelling. 0x0090010E and 0x00900533 stay agree_pdb; their grades are above.

| tracker moves | count |
|---|---|
| per kit (N1_E1FIX) | 1 (a reversal) |

## Gates (`logs/land_check.log`, gated on origin tip 2ac3b39039, `logs/GATED_AT.txt`)
| gate | result |
|---|---|
| header policy | 4 staged sources, 0 gained warnings |
| catalog edits | 2 |
| 3 tables | 0 table lines; self_symbols 1 added, 4 replaced; 3c 1,027 -> 1,027 |
| 3n bookings | 1 added |
| 3d / 3b | 0 symbols lose their last address; 0 residual binders |
| 4 regrade | 5 / 5 MATCH or RELOCATION_MATCH with PASS |
| 5 pk_all | EQ 16, NOADDR 13, NEQ 0 (NEQ_AMBIG included); 0 stopping, 8 listed; 1 booked copy graded EQ per Balverine object |
| 6 vtgate2 | 3 objects, 3 OK |
| 6b | 0 clashes; 2 new selves, 0 defined elsewhere |
| 7d LEAFEQ | 0x009000F2, 0x009004E0, 0x00900517 PASS |
| 7b owner link | new: rc=0, LNK2005 0, LNK1169 0; HEAD owner objects: rc=145, LNK2005 3 plus LNK1169 (the HEAD thin rows' missing `??1` and the Option S duplicates); LNK2005 gained 0 |
| 8 tracker | moves 1 == expected 1; 0 addresses gain a spelling |
| 8b T3 | 1 line added |

- **N1_TOOLS3.** Step 5: NEQ 0, debt copies changed 0 counted as gained, 0 stopping. Step 3d: 0 uncleared.
- **Rows at or above 0x00840000:** 5 / 5.
- **T3 lines fixed:** none. The census finding is closed by this kit.
- **T3 lines added:** `n1_e1fix 0x009000F2`, the reached opt-mode copy.

## Landing block
Queue subject: `land: the two state-group implicit destructors N1_E1C left with no definer are defined again, BalverineCornered by its ctor unit on the shared header and WanderAroundShops by the restored 0x009000F2 unit (PLAN3 kit N1_E1FIX)`

Body:
> 0x0090010E and 0x00900533 included the 0x009000F2 / 0x00900517 sources by the lowercase names N1_E1C renamed, so they compiled the
> 0x009000BC / 0x009004E0 ctor units, which only reference the implicit destructors (DIFFER since N1_E1C).
> 0x009004E0 moves onto engine/CAIStateGroup_BalverineCornered.h, where the destructor is implicit, and emits the ??_G and ??1 EQ.
> 0x00900517 and 0x00900533 are its thin rows, the latter by its exact-case name. The CIntelligentPointer<CThingCreatureBase> deleting
> destructor it reaches is booked addr:004d6915 (EQ).
> WanderAroundShops cannot take that route: the ported unit's /Os CIntelligentPointer<CThing> deleting destructor differs from retail
> 0x004A9710 only by optimisation mode (T3 n1_e1fix 0x009000F2). So 0x009000F2's pre-N1_E1C unit is restored, and 0x0090010E is its thin row.
> Both destructors grade RELOCATION_MATCH again. Tracker moves 1 (0x009000F2 agree_pdb -> split_fixable, reversing N1_E1C).
