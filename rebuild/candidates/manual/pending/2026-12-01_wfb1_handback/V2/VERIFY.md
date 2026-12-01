# V2: adversarial verification of wfb1 pool 2 (porter WFB1P2), batch B2 — 2026-12-01

Rows the porter calls ready: 0x005DF8E0, 0x00864600. Result: **neither refuted; both may land.** Three notes for the lander, no block.
My compiles ran under V2/work (stock vland, no PATCHES, HEAD and new at one LANDVERIFY_WORK path, sandbox root V2/work/rsroot with copied
oracles); the landing marker was absent before each compile. Evidence: V2/work/ev/ (text only; compile dirs cleared with clean.py).
The rows / tests I compiled are cmp-equal to P2/batches/B2/rows and tests; orig/ is cmp-equal to the repo now; my recheck.py HEAD payload
equals the porter's head/payload.json.

## Gates, per row
| gate | 0x005DF8E0 | 0x00864600 |
|---|---|---|
| 1 purity (crawl/purity.py classify + baked_data_addresses + baked_string_addresses) | HEAD baked_address (0x01255800) -> new genuine; no hex literal at all in code (row or test) | HEAD baked_address (0x00643B3B) -> new genuine; no hex literal in code |
| 2 vland HEAD / new | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS |
| 2 strict (LANDVERIFY_STRICT_HEADERS=1) HEAD / new | HEADER_POLICY / RELOCATION_MATCH PASS (better) | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS |
| 3 leaf, relocation-masked | 31 = 31 bytes, MASKED_EQUAL, relocations 1 -> 2, raw differences only inside the gained field | 18 = 18, MASKED_EQUAL, 1 -> 2, same |
| 3 the gained relocation | +0x17 DIR32 `??_7CAnimComponentStrikeSpeedMultiplier@@6B@`; retail dword there = 0x01255800 (read from Fable.exe); table line (sym, 01255800, witness 005dd670); data_vas: vftable RTTI .?AVCAnimComponentStrikeSpeedMultiplier@@; PDB: egod_carved_names only (one PDB: allowed, owner 2026-11-30) | +0x5 DIR32 `?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ`; retail dword = 0x00643B3B; table line (sym, 00643b3b, witness 00864700); PDB: Ego_r + FableWin; landed row 0x00643B3B exists; its status reads three ways (name_gate: agree_pdb; porter callee_abs: TABLE / split_fixable; landed source + self_symbols.tsv: self `?IsAwareOfThing@CTCPerceiveThing_Methods@@QAEJXZ`, a stand-in): an existing condition this row does not change |
| 3 other relocations | `??2@YAPAXI@Z` -> 0x00BFEA1A (retail call target equal, tabled) | call -> 0x00864250 (retail equal) as `?IsAwareOfThingImplementation@?A0x<path hash>@@YI_NPBVCThingAICreature@@PBVCThing@@_NP8CTCPerceiveThing@@BE_NXZ@Z`: the Ego_r + FableWin spelling but for the build-path hash, exactly the landed twin 0x008645E0's form (hash merged by witness501s / land_check / pk --merge-anon) |
| 4 symbols the object defines (llvm-nm) | one strong: the self. Pick-any: ??0 / ??1 / ??_G / ??_7 of the class and its two bases. pk_all --leaf: 0 NEQ. With --addrs: `??_GCAnimComponentStrikeSpeedMultiplier` EQ at 0x005E0010, `??_GCAnimComponentBase` EQ at 0x005DF5D0, `??_GCIVCountedPointeeBase` EQ at 0x004664E0 (and at every other tabled address). I also read the three retail bodies: each stores 0x012354D0 (= `??_7CIVCountedPointeeBase@@6B@`, the object's relocation) and calls 0x00BFE9BC (`??3@YAXPAX@Z`): relocation targets equal, not only masked bytes. ??0 / ??1 copies are NOADDR, leafref n, reach n (R524-1) | one strong: the self; nothing else defined; pk 0 lines |
| 4 vftable slots v retail (witness501s slots_obj + derive, and rtti-vtables-full.tsv by hand) | `??_7CAnimComponentStrikeSpeedMultiplier@@6B@` 9 / 9 = retail 0x01255800; `??_7CIVCountedPointeeBase@@6B@` 2 / 2 = retail 0x012354D0; **`??_7CAnimComponentBase@@6B@` (the porter did not compare it: "no table line")**: retail 0x01255648 (data_vas RTTI) has 9 slots = 0x005DF5D0, 0x0042D930, 7 x 0x00BFEA08 (__purecall); the object emits ??_E, Delete, 7 x __purecall: equal | no vftable |
| 4 duplicate strong definer | no other rebuild/src file defines `CAnimComponentStrikeSpeedMultiplier::Alloc` | no other file defines `IsAwareOfThingMoreGenerous` (the hits in 00864d00 / 00864250 are comments) |
| 5 row-local class for a headered class (R520-2) | none: engine/CAnimComponentStrikeSpeedMultiplier.h with existing opt-ins; the row-local 3-dword model is removed | none: engine/CTCPerceiveThing.h + NCreatureAI.h, existing opt-ins |
| 6 __asm / naked / _emit / volatile / pragma | none | none |
| 7 shape | RESULTS.tsv: header + 2 lines, both ACCEPT, one per rows.txt address; no file over 300 KB, no binary, no oracle.tsv, no byte dump; orig/ = repo | same |

## Table, moves, T3
- apply_table --dry (my sandbox copy, cmp-equal to the repo table): delete 1, add 1, misses 0, multi-target 21 -> 21.
  - delete `?h_00864600@@YGHHPAX@Z` 00864250, witness 00864600: the new object no longer emits it; no other source declares it.
  - add `?TransferBinaryIn@CAnimComponentStrikeSpeedMultiplier@@UAEXAAVCMemoryDataInputStream@@@Z` 005dbee0, witness 005df8e0: slot 6 of the vftable
    the new object emits, Ego_r + FableWin spelling, equal to the target's landed self. No non-PDB add.
  - Slots 0 (0x005E0010) and 5 (0x005DB470) are correctly withheld (targets' selfs are other spellings, R527-1).
- EXPECTED_MOVES.tsv's three status changes match evidence/trkdiff_B2.txt (its fourth line, 0x005DBEE0, has no status change). I did not re-run the tracker (disk 1.2 GB free); the moves follow from
  the table and selfs I checked.
- T3_PULL: the queue's lines naming the rows or their relocation targets as addresses are nf324 0x005DF8E0 (line 2284), nf311 0x00864250 (1166) and
  baked_address `0x00864600 0x009F5DE9` (3203): the porter's three lines, with the right restore for 0x009F5DE9.

## Notes for the lander (none blocks)
1. **0x00864600 has no header declaration of its self.** The row defines the function inside `namespace NCreatureAI { }` because
   engine/NCreatureAI.h does not declare IsAwareOfThingMoreGenerous. It is a free function, so no row-local class or model is built, the emitted
   symbol is the PDB one, and a later header declaration (F-B1P2-10) is compatible. I found no ruling in BRIEF_NF_BATCH.md for or against;
   the coordinator should confirm it (the porter asks the same).
2. **0x00864600's callee pair is not tabled under its own witness.** After the delete, the table holds 0x00864250's anonymous-namespace spelling under
   witnesses 0x00864D00 and 0x008645E0 only (each with its own hash). That is like for like with the twin's treatment under the hash merge, and the
   dry run closes 0x00864250; the lander may add the landed-path hash line for witness 00864600 if it wants the witness recorded (name_gate reads
   FAIL (1) on that hash line, as the landed twin does).
3. **Missing hand line (R495-2, digest "a binding a landed object has but the table lacks gets a hand line"; severity fix):** the landed 0x005DD670 object's slot 4 emits `?Alloc@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ`
   -> 0x005DF8E0, which becomes a self pair once this row lands and is not in the table (HAND_TABLE_CHANGES.tsv is header-only).
   Also: catalog still reads CMainGameComponent::BeginInputLoading for 0x00864600 until relabel.tsv is applied (vland WARN STANDIN_LEAF "names another function" on the new side until then).

## Not run by me
Tracker dry run, name_gate, laymove, definer link with a planted control: read from the porter's evidence only (consistent with what I measured:
no duplicate definer by source census + llvm-nm; layout lines SAME_OFFSET 4 / 8 / sizeof 12; name_gate 3 -> PASS and 4 -> 1).

## Added after review
- Definer link: the porter stated 2 / 2 before the run and got 3 / 3 (R504-8 miss on the stated count). The extra line is a landed-v-landed
  duplicate of `?IsAwareOfThing@NCreatureAI@@..` from its own control 0x00864D00, equal on both sides; 0 over HEAD. My independent check: the
  only landed `// Leaf:` line naming a `??0` / `??1` / `??_G` of CAnimComponentStrikeSpeedMultiplier, CAnimComponentBase or CIVCountedPointeeBase
  is one `??_GCIVCountedPointeeBase@@UAEPAXI@Z` row (pick-any, and the new object's copy reads EQ); every copy the new object gains is pick-any
  (pk kind column), so no strong duplicate can arise.
- Note 2 stays a note (hash merge covers it; the twin reads the same).
