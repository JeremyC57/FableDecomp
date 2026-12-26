# C_ALIGN_1: seven rows of the definition classes are compiled for size, as the game has them

Account C link-first kit, 7 rows. Six are edited; 0x004E27E0 is a thin row of 0x004E0860 and changes with it. @@THINJOIN@@

## Why

Fable.exe holds these seven functions in two source files that are compiled for size (definition_manager.obj and tc_register.obj). VC7.1 gives such a function an alignment of one byte. The seven addresses happen to be multiples of 16, so the check for alignment refused the size form, and the rows kept 16 with pragmas and helper functions that the game does not have. The owner has accepted the rule for this case (leafeq.py, 26 December; rebuild/oracles/size_stretch.tsv), so the helpers go.

The rule asks for three things, and all seven rows have them: no filler byte before the function, at least ten functions on each side that are proven to have alignment 1, and alignment 1 for this very function in the section list of FableWin.pdb or Ego_r.pdb.

| Row | Function | Alignment at HEAD | New | Size | Bytes equal | What went out | Alloc file it stands in now | FableWin.pdb | Ego_r.pdb |
|---|---|---|---|---|---|---|---|---|---|
| 0x004799A0 | `CEngineLocalDetailLayerDef` constructor | 16 | 1 | 38 | yes | helper `CopyOne`; `optimize("", on)` before the constructor and the second size pragma at the end | - | 1 | 1 |
| 0x004D33B0 | `CKickableDef` constructor | 16 | 1 | 18 | yes | helpers `CopyOne` and `BuildOne` with their pragmas | 0x004D7C2D | 1 | no such symbol |
| 0x004D50A0 | `CCrateStackDef` constructor | 16 | 1 | 18 | yes | helpers `CopyOne` and `BuildOne` with their pragmas | 0x004D8A6A | 1 | no such symbol |
| 0x004E0860 | `CExperienceDef` constructor | 16 | 1 | 42 | yes | helpers `CopyOne` and `DestroyOne`; the same two pragmas; two header switches | - | 1 | 1 |
| 0x004E0900 | `CHeroSuitDef` constructor | 16 | 1 | 26 | yes | helper `CopyOne`; the same two pragmas; two header switches | - | 1 | 1 |
| 0x004E27E0 | `CExperienceDef` destructor | 16 | 1 | 41 | yes | nothing of its own; it stands in the file of 0x004E0860 | - | 1 | 1 |
| 0x004EA1F0 | `CAnimatingObjectDef` constructor | 16 | 1 | 26 | yes | helper `CopyOne`; the same two pragmas | - | 1 | 1 |

The last two columns are the alignment that the section lists of the two PDBs give for this function. The verdict line of leafeq.py for each row, with the counts on both sides, stands in logs/LEAFEQ_R1C.txt.

## What changes in the code

- **0x004799A0, 0x004E0860, 0x004E0900, 0x004EA1F0:** `#pragma optimize("s", on)` stands behind the includes, as in the landed Alloc rows of the same files, and nothing else follows but the constructor. The switch back to speed, the second size pragma at the end and the helper `CopyOne` are gone; in 0x004E0860 also the helper `DestroyOne`.
- **0x004E0860 and 0x004E0900** no longer set FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE and FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE. For size VC7.1 calls the constructors and destructors of the maps by itself, as in Fable.exe; for speed it expands them (133 bytes in place of 42, 70 in place of 26). So for these two rows and for 0x004E27E0 the bytes themselves show that the game compiled them for size.
- **0x004D33B0 and 0x004D50A0** are thin rows of the Alloc rows 0x004D7C2D and 0x004D8A6A now. Neither class declares a default constructor (both PDBs call it compiler-generated), and VC7.1 writes the implicit one in the file of Alloc. The helpers `CopyOne` and `BuildOne` are gone. As in every thin row of an Alloc row, the object holds the body of `Alloc` as well; the check reads the row's own function only.

No header changes. Both switches are set by other rows, so they stay in the headers.

## Three copies in the object of 0x004E0860

| Copy | Home in Fable.exe | Alignment of the home | What the copy had at HEAD |
|---|---|---|---|
| `~map<long, long>` | 0x004DF885 (landed row, 5 bytes: jump to 0x004DD2B1) | the address is odd, no filler byte before it (0xC3): 1 | 16, wrong |
| `~map<long, float>` | 0x004DF96F (no row; the only 5-byte jump to 0x004DD42F in the file) | the address is odd, no filler byte before it (0xC3): 1 | 16, wrong |
| `~CSubDefClassBase` | no landed row and no proven address, see below | - | 16 |

The two map destructors lie in the same size-compiled stretch as the rows, so 1 is right for the copies too.

**`~CSubDefClassBase`.** Seven functions of Fable.exe have its 11 bytes: 0x0042D990, 0x0042DA00, 0x0044C0E0, 0x0044C1D1, 0x0044C52A, 0x007D10E0 and 0x007D1110. No call, no jump and no data word goes to any of them, so nothing proves which one it is. By place it is 0x0044C0E0, directly behind the constructor 0x0044C0C0 (inferred). That one has alignment 16: three filler bytes (0xCC) stand before it. link.exe keeps the first copy that it meets. The object of the constructor 0x0044C0C0 holds a copy with alignment 16 and stands before the object of 0x004E0860 in rebuild/oracles/link_order.txt (line 1906 against 7276), and order_link.py reports no pair in the wrong order for 0044c0c0:004e0860 and 004df885:004e0860. So the copy of 0x004E0860 is not the one in the image.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All seven are equal, and so are the four thin rows that include a changed file.
- **Old object against new object.** Every function and table of the six files was compared, HEAD against kit: size, bytes, relocations, COMDAT selection and all section flags but the alignment. Nothing differs, except: `Alloc` comes in and `BuildOne` goes in the two thin rows. The alignment goes from 16 to 1 for the seven functions and for three pick-any copies in the object of 0x004E0860, see below.
- **The owner's condition.** For each of the seven, size, bytes, relocations, all other section flags and the grade of step 4 equal HEAD's, and bytes and length equal Fable.exe. The class tables keep every slot.
- **Tables.** Each class table keeps all its slots. @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include a changed source.** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** 0x004799A0, 0x004E0860, 0x004E0900 and 0x004EA1F0 still write their constructor; both PDBs call it compiler-generated. They become thin rows of their Alloc rows in C_R1CTOR_1, under the owner's ruling R1.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: seven rows of definition classes are compiled for size as in the game, 7 rows
- Body: 7 rows, 6 of them edited. Five constructors and a destructor of definition classes stood in speed mode only to keep an alignment of 16 that the game does not have. They are compiled for size now, without helper functions. No byte and no name changes.
