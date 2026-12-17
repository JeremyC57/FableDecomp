# P5C_EP_2: five initializers close on their PDB-named datums, one thin thunk gets its datum witness, and the deferred `_$E3` thin row (agent C, PLAN5 round 2), 8 tracker moves

Three kinds of work in one kit. The first two are table-only; the third is the 0x01229B40 row deferred out of P5C_EP_1.

**1. Initializer rewitness (5 rows, TABLE_CHANGES `rewitness`).** Each initializer row below defines a static whose datum is already
agree_pdb under that exact spelling, and its `_$E1` relocates to it (census cache: the row's object binds the symbol at the target).
The table kept a binder elsewhere as the pair's only witness, so the tracker (R498-2) saw no datum for the initializer and kept its per-TU
`_$E1` open (885fa24998). The witness moves to the initializer, the P4B_EP9 AttitudeStrings form. The old witnesses still bind the
spelling, and each keeps its own status (dry run: unchanged).

| initializer | datum | spelling | old witness |
|---|---|---|---|
| 0x0121EA20 | 0x013BACB4 | `?SHOT_CREATION_DUMMY@@3VCCharString@@B` | 0x007C25A0 |
| 0x0121EBA0 | 0x013BACE4 | `?ST_HEAD_TURN_H@@3VCCharString@@B` | 0x00752640 |
| 0x0121EBC0 | 0x013BACE8 | `?ST_HEAD_TURN_V@@3VCCharString@@B` | 0x00752640 |
| 0x01223FC0 | 0x013C82F8 | `?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A` | 0x009A2000 |
| 0x01224C50 | 0x0143E8EC | `?NullString@CScriptThing@@1VCCharString@@A` | 0x00E39140 |

**2. Datum witness (1 thin row, DATUM_WITNESSES).** 0x0122AAD0 is already an Option S thin row of 0x012243D0 (CNavQuadTree::BlockedNode).
Its `_$E2` binds `?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A` at 0x013D2D2C (agree_pdb), but the table witness is the
initializer, which stays (rewitnessing it would reopen 0x012243D0). The line is measured at step 4w. The thin row is an owner; its parent 0x012243D0 is not (it has local class models where shared headers exist, so it stops the strict-header regrade; the kit does not change it).

**3. 0x01229B40, the `_$E3` thin row of 0x0121EF70 (deferred from P5C_EP_1).** The stand-in thunk becomes an Option S thin row that includes
the initializer's file (PLAN4 R1), so VC7.1 emits `_$E3`, the atexit destructor of the lifetime-extended temporary `_$S2` (0x013BADD8)
that NFire::OPINION_SOURCE_DEF_NAME binds. The stand-in datum spelling `?g_AutoTinyThunkObject_013badd8@@3UAutoTinyThunkTarget@@A` loses its last
binder and is deleted. It was deferred because 0x0121F7A0 (also `_$E3`, another TU) would have moved backward. The per-TU tracker rule
(885fa24998) settles that: the dry run shows 0x0121F7A0 agree_std -> agree_std.
- DECISIONS.tsv: `_$E3` / `_$S2`, basis `compiler` (decisions_check: all pass).
- 0x01229B40 goes to standin, not agree_std, because `_$S2` is a compiler temporary with no PDB datum to close it.

**Tracker moves: 8** (EXPECTED_MOVES = dry run):
- 0x0121EA20, 0x0121EBA0, 0x0121EBC0, 0x01223FC0, 0x01224C50: standin -> agree_std;
- 0x0122AAD0: standin -> agree_std;
- 0x01229B40: split_unknown -> standin;
- 0x013BADD8: split_unknown -> agree_descriptive.

No record moves backward.

Per kind: rewitness 5 passed; datum witness 1 passed; thin pair 1 passed (2 moves). The other P5C_EP_2 candidates from the round-1 list
(0x0121A040 / 0x0121A360 / 0x0121ED80 with `CStatic_<addr>` stand-in types, R2; 0x0121A3B0 / 0x0121ED70 with hand thunks; 0x0121E260 /
0x0121F260 / 0x0121F7E0, which have no thunk) are unopened. They need row builds and go to the next EP kit.

## Gate

Gated at d6292b8771 (second gate): **KIT_P5C_EP_2_GATES_PASS**. The log is `logs/land_check.log`.
The first gate stopped at step 4: the parent 0x012243D0 was listed as an owner and failed the strict-header regrade (HEADER_POLICY, local models). It is no longer an owner.

| Step | Result |
|---|---|
| 1 | include_gate: 2 changed paths, 0 includer lines |
| 3 | 6 table lines (1 delete, 5 rewitness); multi-target 44 -> 44; 0 descriptive lines left on an old spelling |
| 3d / 3b | 1 symbol loses its last address (the deleted stand-in `?g_AutoTinyThunkObject_013badd8@@3UAutoTinyThunkTarget@@A`); residual binders 0 |
| 4 | regrade **3 / 3** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4w | datum witnesses: 1 added (measured: thin row + hash, `_$E2` relocation to the datum, table name) |
| 5 | pk_all EQ 5, NOADDR 6, NEQ 0 gained |
| 6 / 6b | vtgate2: 1 object with a vftable, OK; strong-definition 0 clashes (2 HEAD debt); 0 new selves |
| 7d | LEAFEQ PASS on 0x01229B40 (10 bytes, 2 relocations) |
| 7b | owner link: LNK2005 / LNK1169 lines 0 on both sides, 0 gained |
| 8 | moves **8**, expected 8; 0 addresses gain a spelling outside EXPECTED_MOVES |

## Known

- 0x013BADD8 has a descriptive_names line `_$S2 style ...` that calls the compiler's temporary name a Lionhead-style descriptive name.
  The kit leaves it (EXTRA_RULES: per-TU compiler names take no insufficient-evidence note and no retirement by table edit); it is for the
  TRUTH lane. That line is why 0x013BADD8 reads agree_descriptive.
- A screen of the census cache found these 6 as the only standin `_$E` rows whose datums are all agree_pdb under the bound spelling. The
  WATER_MESH file-static initializers also bind the stand-in `?g_angle_012a1130@@3NB`, so a tracker change alone would not close them.
- None of the rows or addresses are in RESERVED.tsv or SHARED_ROWS.tsv.

## Landing block

- Queue subject: `land: P5C_EP_2, five initializers rewitnessed onto their agree_pdb datums, the BlockedNode thin-thunk witness and the _$E3 thin row 0x01229B40, 8 tracker moves`
- Body: `Table rewitness of five PDB-named datums (SHOT_CREATION_DUMMY, ST_HEAD_TURN_H/V, g_PendingLoadedGlyphs, CScriptThing::NullString) from a binder to their initializer closes the per-TU _$E1 rows; a datum_witnesses line closes the CNavQuadTree::BlockedNode thin thunk 0x0122AAD0; 0x01229B40 becomes an Option S thin row of 0x0121EF70 (_$E3 of the temporary _$S2) and the stand-in datum spelling goes. Gated: 8 moves = expected.`
