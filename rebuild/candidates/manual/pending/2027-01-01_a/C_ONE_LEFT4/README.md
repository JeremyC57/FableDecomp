# C_ONE_LEFT4: the last addresses with a second name outside ED6's rows

58 rows, all proven by the builder, built on b806cadb10: 11 rows with names of their own addresses or callers, 15 rows with a local `TWO_PI`, the unit 0x0087D590 with its 21 thin rows, 6 rows for OnAnimationLoaded, and 4 rows that only read the changed header (0x0062EBC0 0x0062F6D0 0x0087C8B0 0x0087CD50; their objects define and use the same names as before). Every own function keeps its bytes and its call targets. No asm, no volatile, no new inline control, no new compiler flag.

**What to read**

- **LHA::CEventPlayOptions gets the names of the type records.** The method list of the class stands in Ego_r.pdb, Ego_d.pdb and FableWin.pdb (no symbol for any of them):

| Address | At HEAD | Now | Parameter types in the type record |
|---|---|---|---|
| 0x00C0A860 | SetLoopCount | `OverrideLoopCount(int)` | int |
| 0x00C0A880 | SetInterruptable | `OverrideInterruptable(bool)` | bool |
| 0x00C0A8A0 | SetFlag16 | `OverrideGainFaderSend(unsigned int, bool)` | unsigned int, bool |
| 0x00C0A8C0 | SetFlag | `OverridePitchFaderSend(unsigned int, bool)` | unsigned int, bool |

  - The bodies of the two FaderSend functions differ only in two offsets and in the helper that they call. 0x00C0A8A0 uses +0x2A and +0x4C: `WhichGainSendFaders` (offset 42) and `Params.GainSendFaders` (48 + 28). 0x00C0A8C0 uses +0x2C and +0x4E: `WhichPitchSendFaders` (44) and `Params.PitchSendFaders` (48 + 30). The member names and offsets are those of Ego_r.pdb.
  - 0x00C0A860 stores `Params.LoopCount` (+0x48), 0x00C0A880 `Params.Interruptable` (+0x54).
  - Their four descriptive lines are replaced: the basis is now `best-evidence:pdb-type-record`, as for 0x00AAB7D0 and 0x00ADD160. The tracker knows only symbols, so without the line it would call the names unverified. The callers 0x00AABD50 and 0x00AABF60 use the new names.
- **0x006D4D00 is `CIntelligentPointer<CThingAICreature>::Get() const`.** The class is proven: the function stands in tc_followed.obj between 0x006D4CE0 and 0x006D4D10, and the RTTI of the table 0x0123E7E0 names it. The member is best evidence: `?Get@`, `??C` and the private `?GetPointer@` of this class are in the PDBs and compile to the same jump. Nothing in Fable.exe calls the address. It has a DESCRIPTIVE line.
- **0x00C2D0C0 is the constructor `CAtmosLimits(long, long)`.** libpk is in no PDB name set, so the name is descriptive, as libpk/CSoundAtmos.h declares it and 0x00C14E40 uses it.
- **0x00A0CCD0:** only the Leaf line and the note change. The PDB spells the parameter `_W`; the lane builds `G`. DESCRIPTIVE line as for 0x00A0CBB0.
- **0x00A96E40 and 0x00AD3A10 are written on stlport/fable_map.h** instead of a local copy of the STL class. The other members of the tree that their objects contain are equal to their homes (0x004507A1 0x00451046 0x004518E1 0x004CF810 0x004CFF70 0x004CFFB0 0x004D0740).
- **`TWO_PI` is gone.** 15 rows and engine/CombatActionTurningPredicate.inl had it as a local constant; the plain value stands in the expression now, for 0x00875120 and 0x00BAA870 too (HEAD wrote 6.28318548f and the double 6.2831854820251465, both the same number as `(double)6.2831855f`). Only 0x0087D590 and its thin rows read the .inl file.
- **engine/CCombatActionBase.h: an existing switch changes what it does.** Under FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30 a `public:` written for one accessor also covered `OnAnimationLoaded`. The three PDBs have it protected (`MAE`). It is protected now; the members after it keep their access. 0x0062F3B0 0x0062F6F0 0x00867A70 0x008B8050 and the thin rows 0x008B8700 0x008B8840 refer to the right name now.
  - 33 rows read the switch; all were compiled before the build and are equal. Eight of their objects hold a class table. In the six rows above it goes from GATE2 BAD (slot 68 only) to GATE2 OK; 0x0062EBC0 and 0x0087E690 were OK and stay OK. 0x0087E690 sets FABLE_RETAIL_VT_CCOMBATACTIONBASE, which leaves the edited lines out, so it is not in the kit.
  - The table has no line for the public spelling, so none is deleted.

**Table lines written by my script, not by the builder (logs/tabdel.txt has the proof per line)**

| Address | Line that goes | Why |
|---|---|---|
| 0x0124F2B8 | `_TWO_PI` | no object binds it |
| 0x0042AC25 | `??1?$list@PAVCObserver@NUISystem@@..` | the address is the base class destructor `??1?$_List_base@..`. The list destructor is the jump at 0x0042B702, booked in NOHOME_BOOK.tsv because six landed rows outside the kit hold an unused copy (0x0041E3F6 0x0041E641 0x0042BE7B 0x0042BEC0 0x0055CB10 0x0055CBE0) and none has it as its own function; step 3d reads all six as equal to it |
| 0x007F3D60 | `..IsElectrocutable..ABVCThing@@@Z` | no landed object has this spelling |
| 0x013B8B10 | `?CrimeText@..@@3PAVCCharString@@A` | no landed object has this spelling |
| 0x00A96E40, 0x00AD3A10 | `??0?$_Rb_tree@..` | the addresses are the map and the set constructor, with the tree copy in place |

**No edit needed, looked at for C_ONE_17:** 0x0121445B and 0x01214437 call `??1CEmitterAddCellVisitor@@UAE@XZ` and `??1CAmbientEmitterUpdateVisitor@@UAE@XZ` (objects compiled at b806cadb10); all 7 rows that use 0x013D2834 have the PDB name; 0x013B7CE4 is read as `gIME` + 0x0C. C_ONE_17 needs no kit.

## Tests

All 58 rows pass (logs/kit_tests.log). 10 tests are changed.

- 0x006D4D00, 0x00C2D0C0, 0x00A96E40, 0x00AD3A10, 0x00C0A8A0 and 0x00C0A8C0 have new tests that run the row's own object. 18 wrong variants (2, 2, 3, 3, 4, 4) all fail them.
- In 0x00C0A860, 0x00C0A880, 0x00AABD50 and 0x00AABF60 only the names change, in 0x00AABD50 only in comments.

## Checks

| Check | Result |
|---|---|
| strict leaf and headers | 58 / 58 |
| tests | 58 rows, 0 not PASS |
| 3d, landed rows that still use a deleted name | rc 0, with one booking (0x0042B702, six copies equal) |
| 5, copies (pkgate) | PASS |
| 6, class tables | 8 objects, 0 bad, 0 refused |
| 6b, strong definitions, with the kit's texts in the tree | 613 self hits, 0 clashes, 25 from HEAD; 104 objects hold a copy of a new own name, all identical |
| 7b, owner link | 0 gained; with each unit linked once 4 double definitions, with every thin row as its own object 51 as at HEAD |
| 4c, call targets | 624 references, 0 bad, 2 rows not read |
| pre-check | KIT_C_ONE_LEFT4_PRECHECK_PASS, 9 moves as in EXPECTED_MOVES.tsv |

- **The 2 rows not read by 4c are 0x00A0CCD0 and 0x00AABD50**; the tool looks for a spelling of their own function that the object does not have. I read both new objects by hand: bytes equal, all call targets right, 0x00AABD50 calls the two functions under their new names. The one reference of 0x00A0CCD0 without a table line is the empty wide string at 0x0122D70C, as at HEAD.
- **The pre-check ran twice.** The first run stopped at the tracker because EXPECTED_MOVES.tsv had only 3 of the 9 moves. The other six follow from the table lines that go: 0x0042AC25 0x007F3D60 0x00A96E40 0x00AD3A10 0x0124F2B8 0x013B8B10. Nothing else in the kit was changed between the runs.
- **0x013B8B10 ends as `agree_unverified`.** The PDBs name the array only in `dynamic initializer for 'CrimeText'` of tc_hero_stats.obj; they have no symbol for the variable itself.
- **The builder ran three times.** I stopped run 1, because two rows had no census entry; the census script then measured them. Run 2: the unit 0x0087D590 and its thin rows were missing in MODEL.tsv. Run 3 is this kit.

## Not checked

- The tests that hold their own copy of the function (HEAD's form) do not run the new object; for these rows the proof is that the object is equal to Fable.exe.
- Nothing in Fable.exe calls 0x006D4D00, so its member name rests on the PDB members of the class and on the neighbours only.

## Landing

- Queue subject: `land: the sound event options get the names of their type record, and ten more addresses end with one name`
- Body: `LHA::CEventPlayOptions uses the method names that all three PDBs have in its type record. The constant two pi has one name in the whole tree, OnAnimationLoaded is protected as in the PDBs, and two copy constructors of std::map and std::set use the shared STL header. No own function changes a byte.`
