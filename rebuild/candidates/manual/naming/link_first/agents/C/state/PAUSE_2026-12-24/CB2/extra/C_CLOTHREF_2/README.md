# C_CLOTHREF_2: the mesh primitive loader holds no used copy that differs from its home

Account C kit (builder CB2): 3 rows, 1 shared header. It closes the open work that C_CLOTHREF_1 named for 0x00A91640. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. After C_CHUNKEDFILE_2, which gave 0x00ABD150 its present text.

## 1. What changes, and why

**Problem.** The object of 0x00A91640, C3DPrimitive2::InitialiseFromMeshFileData, held seven copies of landed functions that differ from Fable.exe. Five of them were used. The function matches only with `/d2inlT106`, and with that flag the shared STLport text gives other bytes for the vector members in the same object.

**Cure.** InitialiseFromMeshFileData stays byte-equal, 4344 bytes.

| Home | At HEAD | Now |
|---|---|---|
| 0x00A96A90 `erase` of vector<C3DVertex2> | copy differs, used | declared, no copy |
| 0x00A97040 `_M_fill_insert` of vector<C3DVertex2> | copy differs, used | declared, no copy |
| 0x00A96B30 `_M_insert_overflow` of vector<C3DVertex2> | copy differs, used | no copy; only the function above called it |
| 0x0075C040 `resize` of vector<C3DVector> | copy differs, used | copy is identical |
| 0x0066E370 `_M_insert_overflow` of vector<C3DVector> | copy differs, used | copy is identical |
| 0x0075BB00 `_M_fill_insert` of vector<C3DVector> | copy under another name (public) | copy is identical and has the home's name (protected) |
| 0x00A97CE0, 0x00A97AB0 `_M_insert_overflow` of two vectors of counted pointers | copy differs, not used | as at HEAD |

**Why three members of vector<C3DVector> stand in the row.** Declarations came first and do not work here. With `resize`, `_M_fill_insert` or `_M_insert_overflow` only declared, or with `extern template` for one of them at the end of the file, InitialiseFromMeshFileData has 4330 bytes against 4344: the compiler needs their bodies in view. So `resize` and `_M_insert_overflow` are written out for C3DVector with STLport's statements. `_M_fill_insert` comes from the shared header, with five landed switches.

**The two `noinline`.** Fable.exe calls `resize` 0x0075C040 and `__uninitialized_copy` 0x0066DDF0.

| Form | Result |
|---|---|
| `resize` with plain `inline` | InitialiseFromMeshFileData 4492 bytes against 4344 |
| `__uninitialized_copy` with plain `inline` (the header's text) | the copy of 0x0066E370 has 303 bytes against 270 |
| `__uninitialized_copy` only declared | the copy of 0x0075BB00 keeps a value in another stack slot |
| both `noinline` | every copy is identical |

`resize` was `noinline` at HEAD already. The two loops that Fable.exe has expanded in 0x0066E370 are helpers with plain `inline`.

**A name.** `_M_fill_insert` of vector<C3DVertex2>, 0x00A97040, was public; it is a protected member of STLport's vector, as the landed 0x0075BB00 has it. The home, 0x00A91640 and 0x00ABD150 spell it so now.

**Header.** engine/C3DClothPrimitive.h: the switch FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR declared the destructor as not virtual. Both PDBs have it virtual (`??1C3DClothPrimitive@@UAE@XZ`), and slot 0 of the class table is the deleting destructor 0x00A96000. The switch takes the same branch as FABLE_RETAIL_C3DCLOTHPRIMITIVE_VIRTUAL_DTOR now. Only 0x00A91640 sets it.

**Rows (3).** 0x00A91640 0x00A97040 0x00ABD150

## 2. Copies, tests, checks

**The two copies that stay.** 0x00A97CE0 and 0x00A97AB0: 318 bytes against 218. Nothing in the object refers to them (`pk_all.py`: not used, not reached). Cures tried for 0x00A91640 0x00A97CE0 and for 0x00A91640 0x00A97AB0: the four range helpers that these two call in Fable.exe (0x00A95820, 0x00A95860, 0x00A95750, 0x00A95790) only declared, which gives InitialiseFromMeshFileData 5684 bytes; the same four with a `noinline` body, 5686 bytes; `extern template` for one of the two members, 4167 and 4192 bytes. They do the same as the homes (`emu_valid.py --mem insert:8:0/0 --mut`): for each of the two 60 runs, every block run in home and copy (16/16 and 34/34), 55 of 56 deliberate mistakes found. The one not found, in both: +109 `lea edx, [esp + 0x28]`, the address of the tag argument for `__destroy_aux`, which that function never reads.

**Homes that turn pick-any.** SELECTION

**Outside copies.** OUTSIDE

**Class tables.** VTAB

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all three, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py`): SIGS
- The landed rows that include engine/C3DClothPrimitive.h and do not set the switch have the same preprocessed text with the headers of HEAD and with those of the kit (`equiv_check.py`): EQUIV
- Build: BUILT. Behaviour tests: TESTS
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the mesh primitive loader holds no used copy that differs from its home
- Body: 3 rows. The object of C3DPrimitive2::InitialiseFromMeshFileData held five used copies of vector members with other bytes than Fable.exe. Three are declared now, and the others equal their homes. C3DClothPrimitive's constructor switch declares the destructor virtual, as both PDBs have it.
