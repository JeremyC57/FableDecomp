# runs/held_rsVd (agent BEH22, 2026-12-06): ~CThingVillage 0x0083B390 + thin ??_GCThingVillage 0x00529A40, with the R-LINKORDER-1 record

PRIORITY beh22 item 1 (landing beh21 ruling 1). BEH21 graded both rows and held them until this record exists. Re-graded here at HEAD
1897f50bb3. No header changes: HEADERS/ is empty, because the CThingVillage.h / CThingGameObject.h / CThing.h opt-ins these rows use landed
with rsV. Not a T3 line's port: land_check's holds stage finds no T3 line, lock or open claim naming either row.

| address | old self | new self | grade (strict headers + strict leaf) | test |
|---|---|---|---|---|
| 0x0083B390 | `?Dtor@@YIXPAUC@@@Z` (made-up free function) | `??1CThingVillage@@UAE@XZ` (Ego_r + FableWin) | RELOCATION_MATCH | PASS (`0083b390_TEST PASS`, registered) |
| 0x00529A40 | `?ScalarDeletingDestructor@CThingVillage@@QAEPAXI@Z` (made-up) | `??_GCThingVillage@@UAEPAXI@Z` | RELOCATION_MATCH | PASS (`PASS_00529a40`, registered) |

Change from BEH21's draft: 0x0083B390 now defines exactly the ctor row 0x005299C0's opt-in set. It adds `_OPERATORDELETE`, the CThingPhysical,
CThingGameObject and CThingVillage `_CTOR` declarations, `_CURRENTGRAPHIC` and `CENGINEGRAPHIC_CTOR`. With that, both TUs see one CThingVillage
definition. The dtor bytes are unchanged (EQ 11). The dtor TU's `??_G` now calls `??3CThing@@KIXPAX@Z` (34 bytes) and no longer the global
`??3@YAXPAX@Z` (36 bytes). This is the copy retail's own dtor TU would have emitted.

## R-LINKORDER-1 record: ??_GCThingVillage@@UAEPAXI@Z, all four conditions
1. **Compiler-generated.** `??_G` is the scalar deleting destructor. It is reached only through vftable `??_7CThingVillage@@6B@` slot 0
   (`??_E` is its weak alias, since the class has no `operator delete[]`). The retail scan in `logs/evidence/retail_refs.txt` finds one
   absolute reference to 0x00529A40 in the whole image, the vftable slot at 0x012451BC.
2. **Retail's bytes prove the link order** (`logs/evidence/`):
   - Retail vftable 0x012451BC slot 0 = 0x00529A40 (`retail_vftable_slot0.txt`). That copy is 28 bytes in the call form:
     `push esi ; mov esi,ecx ; call 0x0083B390 ; test [esp+8],1 ; je ; mov ecx,esi ; call 0x004C73B0 ; mov eax,esi ; pop esi ; ret 4`
     (`retail_00529a40.dis`). ~CThingVillage is not inlined, so the TU that emitted it did not define the destructor.
   - 0x00529A40 sits in the 0x005296B0..0x00529C30 COMDAT block of the TU that inlines the CThingVillage ctor 0x005299C0. Its neighbours
     are 0x005298C0 `??_GCThingGameObject`, 0x005299C0 ctor, 0x00529A20 ModifyHealth and 0x00529AA0 CThingHolySite. The dtor is far away,
     at 0x0083B390, in the thing_village TU's range (0x0083B340 ConstructFromParams, 0x0083B3A0 GetProperties).
   - The retail dtor 0x0083B390 is `mov [ecx],0x012451BC ; jmp 0x00838A00` (`retail_0083b390.dis`). It stores the vptr, so its TU had to
     emit the CThingVillage vftable and therefore a `??_GCThingVillage`. VC7.1 /O2 inlines the TU's own destructor there. Our dtor object
     shows that form: 34 bytes with the vptr store, `call ??1CThingGameObject@@UAE@XZ` and `call ??3CThing@@KIXPAX@Z` (`obj_0083b390_G.dis`).
   - No such inlined copy exists in retail. The scan finds only two stores of 0x012451BC (ctor 0x005299E8, dtor 0x0083B392) and one call to
     0x0083B390 (from 0x00529A43). So the linker kept the ctor TU's copy and discarded the dtor TU's. One TU cannot give both forms: the
     dtor's own bytes need the vptr store, which forces the vftable and its `??_G` into the dtor TU with the destructor inlinable.
3. **The EQ copy lands pick-any, and the definer link adds nothing** (`logs/evidence/deflink.txt` is the symbol census and
   `logs/evidence/link.txt` is a real VC7.1 3077 link.exe: `/dll /noentry /nodefaultlib /force:unresolved`):
   - `??_GCThingVillage` is defined in three objects, all COMDAT selection 2 (Any): HEAD 0x005299C0 (28), this run's 0x00529A40 (28,
     RELOCATION_MATCH to retail as the row itself) and 0x0083B390 (34).
   - The 28-byte copies of 0x005299C0 and 0x00529A40 are identical (`obj_005299c0_G.dis` = `obj_00529a40_G.dis`): same TU text, since the
     thin row includes the ctor row.
   - Link {0x005299C0, 0x0083B390}: 0 LNK2005.
   - Link {0x005299C0, 0x00529A40}: 1 LNK2005, `??0CThingVillage@@QAE@XZ`. That is the thin-row pattern itself (Option S); landed
     0x005298C0 `#include`s the same ctor row, so its object carries the same pair. The dtor row does not add it.
   - Link of all three: still that 1 LNK2005, the same as without 0x0083B390. Adding the dtor row adds 0 duplicates.
   - The census agrees on every set.
   - The vftable slot reader finds every slot pair of both objects' `??_7` COMDATs already in the table: 70 / 140 `have`, 0 add, 0 other
     (`tools/slotderive.py` in the agent workspace). So no derived slot lines.
4. **The NEQ copy is in DEBT.tsv.** In the post-landing shadow (SELF_SYMBOLS + TABLE_CHANGES applied), pk_all on 0x0083B390's object
   reads `NEQ ??_GCThingVillage@@UAEPAXI@Z 34 v 28 at 0x00529A40, pickany, leafref n, reach n` (`logs/pk_post_0083b390.txt`). At HEAD it
   is NOADDR (`PK_new.tsv`), because 0x00529A40's self is still the made-up name. vtgate2 on the same object is `GATE2 BAD` on slot 0 only
   (ruling 9: `??_G bytes NEQ (34)`, `logs/vtgate2.txt`); all other 70 slots are OK. vtgate2 on 0x00529A40's object is `GATE2 OK`, with
   slot 0 `??_G bytes EQ (28)`. `DEBT.tsv` books the copy on 0x0083B390.

Precedents: 0x009F3DA0 (wfm2 P1 DEBT.tsv, `??_GCSurface` 58 v 36, landed with its discarded copy) and the assassins unit
(`pending/2026-12-03_park50_continuation/PRED/assassins/README.md`).

## Checks
- vland: strict headers + strict leaf, `--recheck-landed`, both rows RELOCATION_MATCH + PASS, no RELOC_IDENTITY (`logs/vland_new.log`).
  The only WARN is the naming notice STANDIN_LEAF on 0x00529A40 (catalog `scalar_deleting_destructor'); rsV's 0x005298C0 had the same,
  and no relabel was made there either.
- pk_all at HEAD: 0x0083B390 EQ 0 / NEQ 0 / NOADDR 1. 0x00529A40 EQ 4 / NEQ 0 / NOADDR 4, where the
  `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` pair is EQ_AMBIG 18 v 18 (R-WFB1-AMBIG = EQ, as in rsV). Post-landing: item 4 above.
- Relocation symbols (`logs/pairs.txt`): `??_7CThingVillage@@6B@` 012451bc (tabled, witness 005299c0); `??1CThingGameObject@@UAE@XZ`
  00838a00 (tabled); `??3CThing@@KIXPAX@Z` 004c73b0 (tabled); `??1CThingVillage@@UAE@XZ` 0083b390 is new.
  TABLE_CHANGES.tsv adds that new binding and deletes the made-up `?g_vtbl@@3HA` 012451bc line, whose only witness was the old 0x0083B390
  row. apply_table on a copy: 1 delete, 1 add, 0 misses, multi-target 22 -> 22.
- NF532-4 identity: neither new self is bound at another address or is another landed row's `// Leaf:` (the table has no line for either
  spelling at any other target).
- Tracker (trksim with SELF_SYMBOLS + TABLE_CHANGES; no relabel; slotscreen: no derived lines): EXPECTED_MOVES.tsv has three moves.
  0x00529A40 and 0x0083B390 go from agree_unverified to agree_pdb. 0x012451BC (the vftable) goes from split_fixable to agree_pdb, because
  the `?g_vtbl@@3HA` spelling is gone.
- land_check pre: the claim copy stops only at the claim line (`no claim line starts with 'BEH22'`). The no-claim copy gives PASS: screen,
  holds, results, stale and the HEAD grade + pk on both HEAD objects (`logs/land_check_pre*.log`).
- hdrcheck2 / includer proof / ppcheck: not applicable. There are no headers in this run, and no Alloc row.
