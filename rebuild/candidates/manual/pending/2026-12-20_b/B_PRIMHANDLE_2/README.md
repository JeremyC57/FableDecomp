# B_PRIMHANDLE_2: twenty-two more rows stop emitting wrong copies of ~CEnginePrimitiveHandle, its deleting destructor and its class table

Account B link-first kit (B7), from sheets PRIMITIVEHANDLE_LOCAL, PRIMITIVEHANDLE_LOCAL_2 and PRIMITIVEHANDLE_DTOR. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_PRIMHANDLE_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 8828bb1c32. Gated at 59feb0a775.

**Problem.** The objects of these rows hold pick-any copies that differ from retail: ~CEnginePrimitiveHandle (home 0x0041C4A0; in eighteen rows a copy of 5 bytes that releases nothing), its deleting destructor (home 0x0041C500) and, in thirteen rows, a class table 0x0122F598 with two slots where retail has one. A link may take such a copy. The leaves were right.

**Rows (23): twenty-two callers, and 0x00B38780 (see Homes). The callers' copies before -> after** (bytes; "= home": same bytes and callees as 0x0041C4A0 / 0x0041C500; "none": the object has no such copy)

| Row | ~CEnginePrimitiveHandle | its `??_G` | its class table |
|---|---|---|---|
| 0x0041B800 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x004C0050 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x004DC991 | 5 -> 93 = home | 28 -> 114 = home | 1 slot |
| 0x004DF14B | 5 -> 93 = home | 28 -> 114 = home | 1 slot |
| 0x004E160C | 89 -> 93 = home | 108 -> 114 = home | 2 slots -> 1 slot |
| 0x00548350 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x0054F5C0 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x0064E978 | 60 -> none | 81 -> none | 1 slot -> none |
| 0x00651A7E | 5 -> 93 = home | 28 -> 114 = home | 1 slot |
| 0x0071AFE0 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x0076E620 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x0079D110 | 93 = home | 114 = home | 2 slots -> 1 slot |
| 0x007CA830 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x00839940 | 71 -> 93 = home | 92 -> 114 = home | 1 slot |
| 0x00953630 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x00AF0380 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x00B1A640 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x00B3A180 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x00B3A910 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x00B3AAE0 | 5 -> 93 = home | 30 -> 114 = home | 2 slots -> 1 slot |
| 0x00BBCF70 | 62 -> 93 = home | 83 -> 114 = home | 2 slots -> 1 slot |
| 0x00BFBD80 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |

**Cure.**
- engine/CEnginePrimitiveHandle.h with existing opt-ins in place of the local model: 0x0041B800 0x004C0050 0x004DC991 0x004DF14B 0x004E160C 0x00548350 0x0054F5C0 0x00651A7E 0x0071AFE0 0x0076E620 0x007CA830 0x00953630 0x00AF0380 0x00B1A640 0x00B3AAE0 0x00BBCF70 0x00BFBD80.
- 0x00B3A180 0x00B3A910: engine/CEngineInternalAttachedPrimitive.h too, in place of local models of the attached primitive. The class table 0x012A1A04 of 0x00B3A910 now has its 28 slots.
- 0x00B3A180 0x00B3AAE0: the extra virtual `Release` leaves CEngineInternalAttachedPrimitiveInfo; its table 0x012A1AB8 has one slot in retail.
- 0x00839940: four existing opt-ins of the same headers; its handle copies are now the homes'.
- 0x0064E978: `vector<CEnginePrimitiveHandle>::resize(n)` 0x00443F90 declared only (existing opt-in); retail calls it. The object holds no handle copy and no handle table any more.
- 0x0079D110: the extra virtual leaves the local model.
- 0x00B38780 SetData: the shared header in place of the local model; the inline member is emitted in the address-taking form of 0x008C3510, as in the neighbour 0x0041BE70 (Clear).

No row changes its own name. All twenty-three match as before. One call is respelt: 0x00B3A180 calls 0x00B3A910 as `??0CEngineInternalAttachedPrimitive@@QAE@XZ`, the row's landed PDB name (was `??0CEngineInternalPrimitiveAttached@@QAE@XZ`, a class that does not exist).

**Class tables** (step 6). Six rows read OK in every table: 0x004C0050 0x00839940 0x00B3A180 0x00B3A910 0x00B3AAE0 0x00BBCF70. In sixteen the table 0x0122F598 is cured and every other table is word for word HEAD's. 0x0064E978 emits 0x0122F598 no more; `VT_GONE.tsv` names the landed 0x0041C500, which emits it right.

**Header.** engine/CEnginePrimitiveHandle.h: add-only nested opt-in `FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE`, off by default: the same SetData text, forced. Two rows use it. Retail expands SetData in place in both: 0x00B3A1E4..0x00B3A221 in 0x00B3A180 and 0x00BBD0DE..0x00BBD11D in 0x00BBCF70. With the plain inline the compiler calls SetData there: 0x00B3A180 has 355 bytes against retail's 407, 0x00BBCF70 417 against 476.

**Homes: 0x00B38780** `?SetData@CEnginePrimitiveHandle@@QAEXPAVCEnginePersistentPrimitiveBase@@@Z` changes from strong to pick-any. 0x00B3A180 and 0x00BBCF70 now take the class from the shared header, and the compiler keeps a copy of the forced inline SetData in both objects; nothing calls it. The copies are identical to the home, but against a strong home the link reports the name twice (LNK2005). Retail expands SetData in callers, so it is an inline member with one kept copy, not a function written out of line.
No other home changes. 0x0041C4A0 stays a strong definition; the rows of this kit that hold a copy of it held one before.

**Copies.** `logs/ALLCOPIES.txt` (without the units' own static initialisers `_$E1`). Lines "selection 1 2 DIFF" are copies of strong homes with the same bytes. The name `??0CEnginePrimitiveHandle@@QAE@XZ` has two landed addresses, 0x0041BE50 and 0x005BB9E4 (the size form); the copies equal the first. 0x00AF0380 held a copy of ~CParticleEmitter that differed from its home 0x00AF10E0; its class now declares the destructor, so the copy is gone. The same in 0x00B3AAE0 for ~CEngineInternalAttachedPrimitiveInfo 0x00B3AB10. No PK_DEBT line.
NOHOME_BOOK.tsv: `??_GCEngineInternalAttachedPrimitiveInfo@@UAEPAXI@Z`, slot 0 of the table 0x012A1AB8 that 0x00B3AAE0 stores. The landed row at 0x00B3AB80 still has a stand-in name; its bytes are the shape. Step 6b compares 7 landed copies outside the kit: 5 are IDENTICAL to their homes; 2 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Left out.** 0x005482D0: two landed thunk rows define the same constructor strongly, so the three go into one kit of their own. 0x00485D30 (no form with the shared header matches yet). 0x00B012E0, 0x00B1DFD0, 0x004DC737 and 0x00AFB7C0 come in kit B_VTCURES_1.

**EXPECTED_MOVES (1).**
- split_fixable to agree_pdb: 0x00B3A910.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged. None includes its row.

## Landing

- Queue subject: land: B_PRIMHANDLE_2, twenty-two more rows stop emitting wrong copies of the primitive handle's destructor, deleting destructor and class table; SetData is an inline member
- Body: 23 rows, no new name, one call respelt, one add-only opt-in in engine/CEnginePrimitiveHandle.h. After B_PRIMHANDLE_1, which edits the same header.
