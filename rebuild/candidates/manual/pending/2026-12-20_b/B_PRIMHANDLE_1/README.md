# B_PRIMHANDLE_1: nineteen rows stop emitting wrong copies of ~CEnginePrimitiveHandle, its deleting destructor and its class table

Account B link-first kit (B7), from sheets PRIMITIVEHANDLE_DTOR, PRIMITIVEHANDLE_LOCAL and PRIMITIVEHANDLE_LOCAL_2. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_PRIMHANDLE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at c02c63474c. Gated at 2bab7dbe30.

**Problem.** The objects of these rows hold pick-any copies that differ from retail: the deleting destructor of CEnginePrimitiveHandle (home 0x0041C500) and, in eight rows, a class table 0x0122F598 with two slots where retail has one. In 0x0057CDB5, 0x00BFBBC0 and 0x00BFBC80 the copy of ~CEnginePrimitiveHandle is 5 bytes and releases nothing. A link may take such a copy. The leaves were right.

**Rows (19), the copies before -> after** (bytes; "= home": same bytes and callees as 0x0041C4A0 / 0x0041C500; "none": the object has no such copy)

| Row | ~CEnginePrimitiveHandle | its `??_G` | its class table |
|---|---|---|---|
| 0x00442350 | 62 -> 93 = home | 83 -> 114 = home | 2 slots -> 1 slot |
| 0x004C5690 | 93 = home | 114 = home | 2 slots -> 1 slot |
| 0x004DC9D2 | 89 -> 93 = home | 108 -> 114 = home | 2 slots -> 1 slot |
| 0x004DD728 | 89 -> 93 = home | 108 -> 114 = home | 2 slots -> 1 slot |
| 0x004DE44D | 89 -> 93 = home | 108 -> 114 = home | 2 slots -> 1 slot |
| 0x0057CDB5 | 5 -> 93 = home | 31 -> 114 = home | 1 slot |
| 0x005BBBA5 | 57 -> none | 28 -> none | 1 slot -> none |
| 0x005BBCBE | 47 -> none | 28 -> none | 1 slot -> none |
| 0x006507D5 | 47 -> none | 28 -> none | 1 slot -> none |
| 0x006509F8 | 47 -> none | 28 -> none | 1 slot -> none |
| 0x00650E98 | 47 -> none | 28 -> none | 1 slot -> none |
| 0x00651B04 | 47 -> none | 28 -> none | 1 slot -> none |
| 0x00652FA4 | 47 -> none | 28 -> none | 1 slot -> none |
| 0x00B1FFC0 | 93 = home | 114 = home | 2 slots -> 1 slot |
| 0x00B32E90 | 62 -> 93 = home | 83 -> 114 = home | 2 slots -> 1 slot |
| 0x00BBDCB0 | 62 -> 93 = home | 83 -> 114 = home | 2 slots -> 1 slot |
| 0x00BFBBC0 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x00BFBC80 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |

0x009C8890 holds no copy of the handle. Its copies of `~CIVCountedPointer<const CGroupEntry>` and of `Release` called the pointee's Delete twice at the last release (38 bytes); they now call it once (27 bytes).

**Cure.**
- 0x00442350 0x004DC9D2 0x004DD728 0x004DE44D 0x00B32E90 0x00BBDCB0: engine/CEnginePrimitiveHandle.h with existing opt-ins, in place of a local model with an extra virtual.
- 0x00BFBBC0 0x00BFBC80 0x0057CDB5: the same header in place of a local model without a destructor. 0x0057CDB5 is a size unit: the handle is read in the command line's mode, with an existing opt-in that sets its constructor in place.
- 0x009C8890: the existing opt-in FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER.
- 0x004C5690: the extra virtual `v001` leaves the local model.
- 0x00B1FFC0: the shared classes (engine/CPSCDecalRenderer.h) in place of five local models, with the PDB name and no written destructor (below).
- 0x006507D5 0x006509F8 0x00650E98 0x00651B04 0x00652FA4: `vector<CEnginePrimitiveHandle>::resize(n)` 0x00443F90 declared only (existing opt-in), in 0x00652FA4 `erase(first, last)` 0x00440D70 too. Retail calls both.
- 0x005BBBA5 0x005BBCBE: the destructor declared only (new opt-in below); the source line `// Flags: /d2inlS15` of 0x005BBBA5 goes, since the catalog has no flag for the row and HEAD and kit text both match without it; 0x005BBCBE also takes the existing copy constructor opt-in of its sibling.

One name changes: 0x00B1FFC0 was `??1CPSCDecalRenderer@@UAE@XZ` (the class without its namespace) and is now `??1CPSCDecalRenderer@NParticleEngine@@UAE@XZ` (Ego_r.pdb and FableWin.pdb). Its descriptive line goes. The private alias through which 0x00B1FFA0 calls it stays. All nineteen match as before. The thin rows 0x00645292, 0x0064546F and 0x00643CDA include 0x00652FA4 and are checked with it.

**Header.** engine/CEnginePrimitiveHandle.h: add-only opt-in `FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY`, off by default: the destructor declared only.

**Compiler-generated destructor.** The owner's four conditions (EXTRA_RULES, 2026-12-19) for 0x00B1FFC0:
1. PDB flag: `tpi_flags.py` prints `~CPSCDecalRenderer void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes, read in the exe: 0x00B1FFC0 (175 bytes) stores no vftable of its own. It destroys the two handles in reverse order and jumps to ~CBaseClassNonCopyable 0x0099A300.
3. Match: RELOCATION_MATCH in the implicit form.
4. Name: the PDB spelling.

**Home changes, strong -> pick-any (1).** 0x0041C4A0 stays a strong definition; the rows of this kit that hold a copy of it held one before. Homes: 0x00B1FFC0 (1).

**Copies.** `logs/ALLCOPIES.txt`. Lines "selection 1 2 DIFF" are the copies of 0x0041C4A0: same bytes, the home is strong. No PK_DEBT line. Step 6b compares 4 landed copies outside the kit: 4 are IDENTICAL to their homes.

**Left out.** Twenty-eight further rows of the three sheets: 23 come in kit B_PRIMHANDLE_2 and four in B_VTCURES_1; 0x00485D30 stays as it is (no form with the shared header matches yet).

**EXPECTED_MOVES (1).**
- split_unknown to split_fixable: 0x00B1FFC0.

0x00B1FFC0 moves because its own name is now proven while its only caller, the deleting destructor 0x00B1FFA0, still calls it by a private name; at HEAD the row's own name was only a guess. 0x00B1FFA0 follows in kit B_VTCURES_1.

**Tests.** The rows' landed tests, unchanged. None includes its row.

## Landing

- Queue subject: land: B_PRIMHANDLE_1, nineteen rows stop emitting wrong copies of the primitive handle's destructor, deleting destructor and class table
- Body: 19 rows, one name corrected, one home strong to pick-any, one add-only opt-in in engine/CEnginePrimitiveHandle.h. Before B_PRIMHANDLE_2, which adds a second opt-in to the same header.
