# Kit P4B_R18B (respell_batch.py): C6 pilot, 14 STLport __uninitialized_copy<CCountedPointer<X>> copies onto fable_containers.h, plus the 0x006557A0 SetDynamicCast rider

Agent B, PLAN5 round 18 (brief work order item 2, the C6 `__uninitialized_copy<>()` generator and pilot; plus the coordinator's ruling on
0x006557A0 from item 1). Units: C6_unknown_std_mixed (assign/b, group `__uninitialized_copy<>()`) and D5_shared_counted_pointer (one row).

## C6 pilot: 14 rows, one generator kind (`ccp`, r18/gen18.py)
- HEAD rows are generated stand-ins (`?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z`, local `Elem` / `Tag` structs, `__fastcall`) in the
  "family len50 x31 (template 004477c0)": 50 bytes, no relocations, all byte-identical.
- New body, following the landed rows 0x004477C0 / 0x0084EB90 / 0x0059ADA2 / 0x00AD1990:
  - define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 (the non-POD copy on its native fastcall ABI; no catalog flag change);
  - include engine/CCountedPointer.h and stlport/fable_containers.h, forward-declare X in its namespace;
  - explicitly instantiate `std::__uninitialized_copy<[const] CCountedPointer<X>*, CCountedPointer<X>*>(..., const std::__false_type&)`.
  - The HEAD notes are kept, marked as pre-port. Tests are unchanged (HEAD's print stubs).
- T evidence: the record's target spelling, which the caller's binder already carries. Only rows whose caller is agree_std / agree_pdb
  were taken: 0x0054A140 (caller 0x0054A2A0), 0x0067FCF0 (0x0067FF30), 0x00695B90 (0x00696F00), 0x00763E70 (0x007656D0), 0x00764550 (0x007659F0),
  0x00A45E60 (0x00A46CB0), 0x00A5FCA0 (0x00A5FEF0), 0x00A95750 (0x00A97AB0), 0x00A95AC0 (0x00A97690, pdb), 0x00AA8E40 (0x00AA94E0),
  0x00AB1030 (0x00AB33E0), 0x00AB1120 (0x00AB30A0, pdb), 0x00AD1AE0 (0x00AD26D0, pdb), 0x00B384C0 (0x00B38BB0). The C6 records list no
  duplicate target.
- Catalog: CATALOG_EDITS (14 `Module` lines: Dinkumware `_Uninit_copy<...>` text -> `std`, as 0x00AD1990). ORACLE_EDITS (14 `name` lines
  `std::__uninitialized_copy<T*,T*>` / `<T const*,T*>`). DECISIONS.tsv basis `std`.

## Rider: 0x006557A0 (D5, coordinator ruling round 18)
- `CDefPointer<const CDoorDef>::SetDynamicCast<const CDefClassBase>` (FableWin one-PDB name), P4B_R17A recipe (gen18a `single`).
- Both neighbours are agree_pdb rows whose PDB spelling is listed only in player_gui_draw_modules: 0x0065572D `std::fill<CIntelligentPointer<CThing>*>`
  and 0x0065595C `CEnginePrimitive2DClockSprite::CEnginePrimitive2DClockSprite`. Neither is in placement_guesses or descriptive_names; their
  catalog Modules are `std` / the class.
  - player_gui_draw_modules lists one SetDynamicCast name and the TU holds one copy.
  - So it is count-equal: proven like tc_trap 0x00788DBE in P4B_R17A, with no placement_guesses line.
  - The R16 bracket table had 0x0065595C as a non-anchor; the current tracker grades it agree_pdb.

## Tracker moves: EXPECTED_MOVES.tsv (= the tracker dry run, `logs/tracker_dry.txt`)
15: 14 split_unknown -> agree_std (C6), 1 standin -> agree_pdb (0x006557A0).

## Passed / failed / unopened
C6 `__uninitialized_copy<>()` CCountedPointer group: 14 passed, 0 failed.
- Unopened, these 10 rows go in the next kit:
  - callers not yet agree: 0x00534760, 0x006EFE10, 0x006EFE80, 0x0098BFF0, 0x00AA8F00, 0x00AF0A60, 0x00B82CC0;
  - caller respell needed: 0x00A95820 (+0x00A97F70), 0x00B82DF0 (+0x00B83C30);
  - nested T: 0x007F37E0 (CTCLightningNode::CLightningBranch; engine/CTCLightningNode.h ran cl past 120 s).
- D5: 1 passed.

## Gate
Gated at e98c88f8d6 (`$S/gate_slot.sh bash gate18.sh P4B_R18B OUT`): `KIT_P4B_R18B_GATES_PASS` (504 s; log `logs/gate.log`).
- Step 4: 15 rows LEAFEQ PASS. Step 4b: no header staged.
- Step 5: pk_all EQ 14, NOADDR 31, NEQ 0. 31 no-home pick-any copies are listed (`logs/NOHOME_gained.txt`): the CCountedPointer copy ctor,
  _Construct and placement new COMDATs, and the SetDynamicCast helpers.
- Step 6b: 15 new selves, 28 identical pick-any copies in landed objects, 0 T3 pick-any debt, 2 outside copies listed.
- Step 7b: the owner link is clean. HEAD's stand-in objects gave 14 LNK2005 lines; this kit removes the shared stand-in name.
- Step 8: moves 15 = EXPECTED_MOVES 15. No T3 lines.

## Landing
- **Queue subject:** `land: C6 pilot: 14 STLport __uninitialized_copy<CCountedPointer<X>> copies become fable_containers.h instantiations under their std names, plus CDefPointer<const CDoorDef>::SetDynamicCast count-equal, 15 tracker moves (PLAN5 kit P4B_R18B)`
- **Body:** `The 50-byte generated _Uninit_copy stand-ins whose caller already binds std::__uninitialized_copy over CCountedPointer<X> (agree_std / agree_pdb callers) become explicit instantiations of stlport/fable_containers.h (UNINIT_COPY_FALSE_FASTCALL_PASS26) with Module std, as landed 0x004477C0. Rider: 0x006557A0 sits between two agree_pdb player_gui_draw_modules rows; the module lists one SetDynamicCast name (CDoorDef), count-equal.`
