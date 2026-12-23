# B_QUADRICS_1: twenty-three rows of the quadric mesh optimiser called by their real names

Account B link-first kit (B6; researcher SR30: K3_6). Built at f25bd056b6. Gated at b7f110c5eb. No header edit. Two parts.

**Problem.** The optimiser's container functions stood under stand-in names (`CElement72_00ad0100`, `N00ad54f0::Element`, `SFlagSetPair_00ad6ae0`, `CTCCarryable_OnKill`), and rows of the same class bound others or ran a copy of their own with other bytes. Each has its real name now, and the callers in the kit call it.

# Part 1: container functions (13 rows)

| Row | Name now |
|---|---|
| 0x00AD1A00 | `std::uninitialized_fill_n` over COptimisedFace |
| 0x00AD22C0 | `_Rb_tree::clear` of map<unsigned long, float>, the group map |
| 0x00AD2E80 | `map<unsigned long, float>::clear` |
| 0x00AD4D10 | `vector<COptimisedEdge>::_M_insert_overflow`, protected |
| 0x00AD54F0 | `vector<COptimisedFace>::_M_fill_insert` |
| 0x00AD5CE0 | `CArray<COptimisedEdge>::push_back`; it was a member of `std::vector` |
| 0x00AD62B0 | `std::_Construct` over CUniqueVertex |
| 0x00AD62E0 | `std::__uninitialized_fill_n` over CUniqueVertex, name unchanged |
| 0x00AD6420 | `map<unsigned long, float>::operator[]`, with its allocator |
| 0x00AD6740 | `operator[]` of the contraction map, with its allocator |
| 0x00AD6AE0 | `std::__uninitialized_copy` over CUniqueVertex |
| 0x00AD7C70 | `vector<CUniqueVertex>::_M_insert_overflow`, name unchanged |
| 0x00AD7E80 | `vector<CUniqueVertex>::_M_fill_insert` |

0x00AD22C0 and 0x00AD2E80 are byte-identical and call the same `_M_erase` 0x00AD14E0; nothing in the program refers to either. Both lie between functions of the optimiser. VC7.1 writes a called function before its caller, so the lower one is the tree's (descriptive_names.tsv).

# Part 2: callers (10 rows)

- 0x00AC8840, 0x00AC8960, 0x00ACA2B0, 0x00ACA380 (CIndexList), 0x00AD77F0 (copy constructor of COptimisedVertex) and four rows of part 1 call 0x00AD3A10 as the copy constructor of set<unsigned long>, no longer as its tree's.
- 0x00AC8AE0 (JoinAdjacentFaces) calls 0x00AD5CE0 and 0x00AD4D10.
- 0x00ACA5F0 (LimitGroupCount) calls 0x00AD4E20 and 0x00AD14E0.
- 0x00ACDB80, the constructor of COptimisedPrimitive, calls 0x00AD7E80, 0x00AD54F0, 0x00AD6420 and 0x00AD5CE0. `extern template` lines name the two `_M_fill_insert` functions; without them the row used copies with other bytes.
- 0x00ACA830 (Initialise) calls 0x00AD6740. One `extern template` line does it; at HEAD the row used its own 150-byte copy (the home has 137).
- 0x00AD7400 (`~COptimisedVertex`) calls the three `_M_erase` functions 0x004CF810, 0x00AD14E0 and 0x00AD5240 as members of `_Rb_tree`.

# All parts

**Names.** Members by Ego_r.pdb and FableWin.pdb. No PDB lists the STLport instances; they have the names the shared headers and their callers in the program give.

**Home changes.** Strong to pick-any. Homes: 0x00AD1A00, 0x00AD22C0, 0x00AD2E80, 0x00AD62B0, 0x00AD6AE0. All are template instances of the shared STLport headers. Every landed copy of their names outside the kit equals its home (OUTDIFF.txt).

**Copies.** Used differing copies in the kit rows: twenty-two at HEAD in eight rows, four now in three. The four stand at HEAD unchanged, and the kit changes neither name nor kind of their homes: 0x00AD4010 in 0x00ACA5F0; 0x00AD7050 and 0x00AD85D0 in 0x00ACDB80; 0x00AD64C0 in 0x00ACA830. Unused, as at HEAD: 0x00AC8840 has a differing copy of 0x004292C0, 0x00ACA830 differing copies of 0x004292C0 and 0x004294E2.
Outside the kit no copy of a kit name differs from its home (OUTDIFF.txt).

**Test.** All are unchanged and pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Local models.** None new. 0x00AC8840, 0x00AC8960, 0x00ACA2B0, 0x00ACA380, 0x00ACA5F0, 0x00AD4D10, 0x00AD77F0 and 0x00AD7C70 keep their local STLport and optimiser classes, as at HEAD.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004C3620 0x004C4CD0 0x00528340 0x00528B40 0x0052DE50 0x0052DFD0 0x00630B20 0x00638E50 0x00674790 0x0067B160 0x0067B2E0 0x006F4CC0 0x007ACE20 0x007ADAF0 0x0082F310.

**Left.**
- 0x00ACA830 defines `CQuadric::Clear` 0x00AC6CE0 and `CQuadric::operator+=` 0x00AC6E80 a second time, 0x00AC7750 `CQuadric::EvaluateError` 0x00AC6D50, and 0x00AC96E0 a stand-in for 0x00AC92C0, all strong, as at HEAD. Retail has these functions in one object; a later kit takes them together.
- 0x00513700 binds another name for 0x00AD3A10.

**Moves.** EXPECTED_MOVES.tsv (28).

## Landing
- Queue subject: `land: 23 rows of the quadric mesh optimiser call its functions by their real names, 28 tracker moves`
- Body: `Link-first (account B, B6, kit B_QUADRICS_1): the container functions of QuadricOptimiserInternals over COptimisedFace, COptimisedEdge, CUniqueVertex and the vertex group map take their real names and their callers with them. Eighteen used differing copies go.`
