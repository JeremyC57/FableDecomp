# C_ONE_12B: 24 file-local data objects keep one name in the rows that make, destroy and use them

Second part of C_ONE_12. 47 rows (25 with a text of their own, 22 that include one of these); 47 rows proven by the builder. In all 47 objects every code and data section is HEAD's byte for byte; only names and linkage change. No own name changes. No shared header changes, no new flag for the compiler, no inline control, no new row, no home that changes. No asm, no volatile.

**On top: decisions, open work and what needs reading**

- **30 rows go from agree_std to standin,** allowed by the coordinator on 31 December 2026 (docs/journal/2026-11/COORDINATION_LOG.md, "C_ONE_12B is one kit again; step 4p stays as it is"). Their own names (`_$E1`, `_$E2`) and bytes do not change. All 30 are in EXPECTED_MOVES.tsv.
  - Why: rebuild/oracles/einit_anchors.tsv has an `I` line for 15 initializer rows. It names the datum in the old form (`_NEWLINE`) and holds the hash of the row's old text, so the tracker no longer uses it. The 15 atexit rows followed from it through einit_thunks.tsv. This kit changes neither file.
  - 24 rows of the twelve strings: 0x0121AB3F 0x0121AB5A 0x0121AB77 0x0121ABB1 0x0121ABCE 0x0121ABEB 0x0121E0C0 0x0121E0E0 0x0121E100 0x0121E120 0x0121ED00 0x0121ED20 and 0x01228FD9 0x01228FE3 0x01228FED 0x01229001 0x0122900B 0x01229015 0x012293A0 0x012293B0 0x012293C0 0x012293D0 0x012299E0 0x012299F0.
  - 6 rows of the static maps: 0x01224680 0x012246A0 0x012246C0 and 0x0122ACD0 0x0122ACE0 0x0122ACF0.
  - What a later tracker can use for the twelve strings: order alone places each of the twelve rows on the same procedure when only its own name is withheld (logs/one_at_a_time.txt). With all twelve withheld none is placed (logs/all12_withheld.log), so each place rests on the old line and the neighbours. DESCRIPTIVE.tsv says so for each name.
- **Two lines of TABLE_CHANGES.tsv are added by script** (logs/tablerep.py): the spelling of 0x013BAF24 and 0x013BAF28 in the rows 0x0121F4B0 and 0x0121F4D0, from `@@3VCCharString@@A` to `@@3VCCharString@@B` as their user 0x00814260 has it. The builder leaves them out because the new name is in the table under another file hash; the addresses would keep two names.
- **14 strings go into the unnamed namespace, as the PDBs have them:** 0x013B8BA8 `NEWLINE`, 0x013B8BAC, B0, B8, BC, C0 (the weapon and augmentation descriptions), 0x013BAAF8, FC, 0x013BAB00, 04 (the four signposts), 0x013BAD34, 38 (`SDoorOpenAnim`, `SDoorCloseAnim`), 0x013BAF24, 28 (the boasting names).
  - Evidence: Ego_r.pdb, FableWin.pdb and Ego_d.pdb hold `` `anonymous namespace'::`dynamic initializer for 'NEWLINE'' `` and the matching atexit destructor, and the same for the 13 others.
  - They are written `extern const` inside the namespace. `const` alone gives the bare name `_NEWLINE`, which is what the rows had.
  - The users already spell these names so, up to the file hash. **They do not link to these objects in the form of one file per function;** the hash comes from the path of each source file. That is the coordinator's decision; no external name is made up.
- **8 strings outside any unnamed namespace become external:** 0x013BAF38 and 3C `minimapFilePathArtist`, `minimapFilePathProgmr`; 0x013BAFF4 and F8 `NCombatActionHelpers::WeaponPosLeftFootHelperName`, `WeaponPosRightFootHelperName`; 0x013CAA30 `GNullName`; 0x01436EC4, C8, CC the names of the static maps.
  - Evidence: the PDBs record all eight as file-local (S_LDATA32, no public symbol) and their initializers outside an unnamed namespace. The rows that use them are files of their own here and already bind the external spelling. Each of the eight files says so in a comment line, as decided by the coordinator.
  - Seven of the eight names stand at one address in Ego_r.pdb and FableWin.pdb. `GNullName` stands at two: 0x013D27E4 (row 0x012242D0) stays static and is not in the kit; no user of it takes the external name.
  - No landed object defines any of the eight names (52,441 objects of 4390cc42b0, and 790 objects of today's rows that refer to an address of C_ONE_12).
- **0x01388A7C and 0x01388A80 are `JACK_FLASH_DURATION` and `JACK_POWERUP_DURATION`,** file-local in the PDBs (`?JACK_FLASH_DURATION@?A0xcee9a82c@@3JA` and the like). ego_r.exe and FableWin.exe hold 60 and 40 there, as Fable.exe does, and the landed 0x008D7F10 and 0x008DEC80 already use the names. 0x0121F780 0x0121F7A0 0x0121F7C0 had `g_01388a7c` and `g_01388a80`.
- **Tests, 21 run on the row's own object** (all string rows except 0x0121AB3F). The object's initializer runs before main: exactly one object is made, from the right text and length, by the string literal of the row's object; it is destroyed once, at exit. For the eight external names the test also checks that it is the object of that name.
- **OPEN WORK, 26 rows are in MODEL_TESTS.tsv and keep HEAD's test,** which holds its own copy of the function and is not evidence for the row: the 22 rows that include another one, 0x0121F7A0 and 0x0121F7C0, 0x0121F780, and 0x0121AB3F. The last one has the literal `L"\n"`, which the C runtime has too, so a test cannot ask for the row's object by it; the object's other names carry the file hash or are static.
- **Wrong variants: 69, all 69 are rejected** (logs/WRONG_VARIANTS.txt), over the 21 tests: another text, a second object, another length, and `static` for the eight external names. 20 of the 21 with another text and the 8 with `static` are rejected by the linker, because the test asks for the literal and the object by name; the other 41 fail when they run.
- **Names no PDB holds in decorated form: 22 lines added in DESCRIPTIVE.tsv,** one for each string, with the file-local records above as basis. The two JACK names need none.

## Which name each row writes or destroys

logs/names_12B.txt lists for each of the 47 rows the source, the addresses that the function refers to in Fable.exe and the data names in the row's object. The rows of one source agree, and each maker and destroyer names the same object.

## How the callers were found

All references in the code of Fable.exe to the addresses of C_ONE_12 (1,337 in 823 rows, logs/exeref.py, logs/objneed.py), and for unused copies the symbol tables of the full object set of 4390cc42b0, newer objects where compiled (logs/oldall.py). Outside the kit only 0x012242D0 and its atexit row 0x0122AA60 have one of the old spellings (`_GNullName`), at their own address 0x013D27E4.

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py), as in C_ONE_12A; the builder's own tracker run found the same moves, but for 0x013BAF24 and 0x013BAF28: these two move through the added lines of TABLE_CHANGES.tsv, which that run did not have. 56 moves: 30 to standin, 22 to agree_descriptive, 2 to agree_std, 2 to agree_pdb. The pre-check measures exactly these 56.

## Checks

Head `aebb10fdf4` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `3529862dc2fe9a8ee0b9f468a0f04a5dae964a46`, 46 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 47 / 47 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_12B 47 rows, 0 not PASS
OWNLINK C_ONE_12B: 47 owner objects: new rc=145 LNK2005/LNK1169 lines=9; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 8
strong-definition pre-check: 47 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_12B: 0 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 47 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 0 objects, 0 bad
PKGATE C_ONE_12B PASS
vthead C_ONE_12B: 0 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_12B_PRECHECK_PASS
```

**The 7b line above says `gained 8`; it links one object per row.** The eight are the strings that become external. Each stands in the object of its own row and again in the object of the atexit row, which includes that same file (OPTION_S.tsv lists the eight pairs). HEAD shows none because the names were static. The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_12B: 47 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0`. The gate itself was not run.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- The order of the initializers does not place 0x0121F4B0 and 0x0121F4D0 (gap of 37 procedures for 10 rows); their names rest on the texts and on the user 0x00814260, as at HEAD.
- No test on the own object of the 26 rows above. The game was not run.

## Landing

- Queue subject: `land: file-local strings and frame counts keep one name in the rows that make, destroy and use them`
- Body: `22 strings and two frame counts take the names and the scope that the PDBs record. The rows that construct or destroy them now say the same name as the rows that use them. No function changes a byte.`
