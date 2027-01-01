# C_STRONG_1B: twelve functions that stood wrong beside their own rows

Fourteen rows, all proven by the builder: twelve script rows (constructor, destructor and deleting destructor of four quest scripts), 0x00775C60 and 0x00BA50A0. Every function keeps its bytes and its call targets. One shared header gets a switch. No new row, no name move, no catalog line, no asm, no volatile.

**Real faults of the head, cured here.** In the head's objects of these rows twelve functions that have an address differ from Fable.exe, ten of them strong, so a link could take them in place of the right ones. In the kit's objects every function with an address is equal (logs/control/copies_head_and_kit.txt). The objects also hold inline functions without an address; none of them is reached from a row's own function.

- **0x00CFAC40 0x00D782E0 0x00E8B750 0x00ED7640** (destructors): each text held a constructor of its class of its own, shorter than the real one (121 of 149 bytes, 186 of 246, 123 of 167, 67 of 101), strong and under the real name. Each destructor is now an Option S thin row of its constructor row.
- **0x00775C60**: a strong `map<long,CShopItem>::operator[]` of 142 bytes (home 0x00778280, 189 bytes), and wrong tree increment 0x004292C0 and decrement 0x004294E2. The bodies come from the shared STLport headers now.
- **0x00BA50A0**: cut-down `SetupStaticBlocksBlankTextures` 0x00BA4A40, `GetDiffuseTexture` 0x00BA9360, `GetBumpTexture` 0x00BA95D0, `GetReflectionTexture` 0x00BA9830, `Get2DAlphaMaskTexture` 0x00BA9A70, all strong. The row is now a thin row of the landed unit 0x00BA5260, which does not change and defines the function equal already.

## What needs reading

- **Header switch FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_IMPLICIT_DTOR** in engine/CQ_HangingTreeGoodScript.h (agreed by account A). With it the class declares no destructor and the compiler writes it, as the headers of the three sister classes have it already.
  - FableWin.pdb has the four destructors without source lines, so the compiler wrote them. The same holds for the one deleting destructor that the PDB lists, that of CV_FisticuffsClubScript. The four constructors stand on one line each of q_arena.hpp, q_hangingtreegood.hpp, v_fisticuffsclub.hpp and v_swordinthestone.hpp (logs/pdb_lines.txt).
  - The class stays polymorphic with the same table. 27 rows include the header; only 0x00D6EF20, 0x00D782C0 and 0x00D782E0 differ, and all three are in the kit.
- **Class tables** (logs/class_tables.txt): vtgate2 gives GATE2 OK for all twelve script rows, for the head's object and the kit's. Slot 0 is named: 0x00CFAC20, 0x00D782C0, 0x00E8B730, 0x00ED7620. vtbetter was not needed, because it only judges an object that is not GATE2 OK.
- **The constructors** have an empty body as in the original. Members and base classes come from the shared headers; no local class is left. The verifier's check on the 20 staged sources and tests gives no SHARED_HEADER_AVAILABLE note.
- **0x00775C60**: only switches that exist already. The line FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE of C_USED_2 stays, and `vector<CCharString>::_M_insert_overflow` 0x00433530 is equal before and after. engine/CShopItem.h stands under `#pragma optimize("s", on)`, because the kept copy of the inline `CShopItem()` 0x004D4033 is a size body. Four functions go from strong to pick-any (operator[] 0x00778280, `_M_insert` 0x00777790, `insert_unique` 0x00777860 and 0x00777BA0); 6b finds all copies identical and no strong one outside. Side by side, both states: logs/control/copies_00775c60_head_and_kit.txt (30 of 30 equal).
- **0x00D782C0 stands in MODEL.tsv** although its text does not change. It includes a changed source and also reads the changed header; the builder then asks for a whole equal object. Its three sister rows get the model treatment by themselves. Its own function is proven like theirs.

**Still open after this kit:** the unit 0x00BA5260 holds functions that have rows of their own (eight strong, and pick-any copies of two strong homes). All are equal to Fable.exe, but a plain link refuses the second strong ones. 6b lists the ten as debt of the head. That, and the two wrong getters in 0x00BA48F0, is the mesh unit, the first kit of C_STRONG_2.

## Tests

Ten rows have new tests that run the row's own object (the eight constructors and destructors, 0x00775C60, 0x00BA50A0 with 40,000 random cases and the unit's real getters). The four deleting destructors keep theirs.

Wrong variants (logs/variants.txt): 64 tried, 62 rejected by the test. The other two:
- 0x00775C60 "growing list as before C_USED_2" passes. It changes bytes, not behaviour; the byte comparison rejects it.
- 0x00ED7640 "the timer is not given back" does not link, so it says nothing. Its neighbour "another timer is given back" is rejected.

## Results

- builder, at 584e236673: 14 rows proven, 0 self respellings, 0 table lines, 0 lines left
- strict leaf and headers: 18 of 18 MATCH or RELOCATION_MATCH with PASS
- tests: 14 of 14 PASS
- 3d: orphan_check rc 0
- 6: 156 references, 0 bad; class tables 12 objects, 0 bad
- 6b: 0 clashes, 10 debts of the head (above), 4 names from strong to pick-any, 12 identical pick-any copies
- 7b with one object per unit, as the gate links: 0 duplicate lines, 9 at the head; gained 0. With every row as its own object 9 and 9, gained 0.
- package gate PASS, pre-check PASS

Two earlier runs, for the record. The first had 17 rows with 0x00BA5260 itself changed; 6b refused it (13 clashes) and I took the mesh part out. In the second the test of 0x00BA50A0 was graded FAIL: it printed another pass text than the catalog has for the row. The text is corrected, the cases are the same; the variants of this row ran before that, with the same cases.

Hand-written files: none. No local commit was needed.

logs/ has no edits.patch: it is 467 kB, above the limit for kit logs, because the old test of 0x00775C60 alone has about 4,500 lines. The stage holds the same texts.

## Not checked

- No full link and no run of the game.
- The behaviour tests use stand-ins for what the functions call outside their unit, not Fable.exe in the emulator.

## Landing

- Queue subject: `land: twelve functions that stood wrong beside their own rows are gone`
- Body: `Four quest script destructors, the shop's OnSerialise and the static mesh SetupStaticBlocks each brought shortened copies of functions that have rows of their own, ten of them strong. The destructors are thin rows of their constructors now, SetupStaticBlocks is a thin row of the landed mesh unit, and the shop uses the shared STLport bodies. All functions keep their bytes and call targets.`
