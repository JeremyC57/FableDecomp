# NE2_LINK_1B: the rows that NE2_LINK_1 left out

6 rows, and the thin row 0x0086E740 that includes one of them. Names: PDB spellings (the object and symbol number, or the PDB addresses, are in each row).

| row | name now | was |
|---|---|---|
| 0x00675770 | `CArray<CRandomAppearanceMorph::CBodyPartMesh>::`scalar deleting destructor'` (FableWin.pdb) | `CLandscapeBackgroundPatch_vector_deleting_destructor` |
| 0x0076B4D0 | `std::vector<ParticleAndEndPoints>::`scalar deleting destructor'` (FableWin.pdb) | the same stand-in |
| 0x005C297A | `NInventory::CCategory::`scalar deleting destructor'` (FableWin.pdb) | `CLandscapeBackgroundPatch_ScalarDeletingDestructor` |
| 0x0086EE50 | `std::vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >::resize(unsigned int)` (Ego_r.pdb and FableWin.pdb) | `CRecordVectorVector_0086ee50::resize` |
| 0x0086C4D0 | name right; now on engine/CRandomAppearanceMorph.h and stlport/fable_containers.h (its row-local classes are gone), binds three callees by their landed names | two `CArray<...>::resize` spellings, `~CArray` |
| 0x0086ECA0 | name right; binds 0x006755A0 by its landed name | `~CArray` |

**0x006755A0 is `~vector<CBodyPartMesh>` for every caller now.** Retail calls it directly from 0x00675773, 0x0086C524, 0x0086ED9C and 0x0086EE71: `~CArray` is inline there and adds nothing. Two unreferenced thunks
`jmp 0x006755A0` stand at 0x00675720 and 0x006757F0; one of them is the out-of-line `~CArray`, which of the two is not settled, so neither gets a row here.

**The `~CArray<CBodyPartMesh>` copy stays booked debt.** With `~CArray` inline, VC7.1 emits a five-byte copy of it (`jmp ~vector`) in 0x00675770, 0x0086C4D0, 0x0086ECA0 (and so in 0x0086E740) and 0x0086EE50. HEAD binds that name to
0x006755A0, and the line stays (DEFINER_KEPT.tsv): the landed 0x00675820, 0x00675980 and 0x00675B10 define it too. The copies are booked with `--pk-debt`: nothing refers to them, and they are comdat_cmp IDENTICAL to the
copy in 0x00675B10. respell_batch wrote the lines of 0x00675770 and 0x0086EE50; it skips 0x0086C4D0, 0x0086ECA0 and 0x0086E740, because the name is one they give up, but gate step 5 counts those copies too. Their lines are
added after the same three checks (0x0086E740 has the `// Pick-any:` note in the parent it includes). So 0x006755A0 still reads split in the tracker, although no landed object calls it by the wrong name any more. To close it: 0x00675820 and 0x00675980 (their row-local `~CArray` frees in place, 14 bytes)
take the inline form, the name is booked at one of the two thunks, and the table line goes. Three rows, not link-blocking.

**0x0086ECA0** is the parent of the thin row 0x0086E740 (TH1_THIN_F6_1). That row's own file is as at HEAD; its own function is compared again against HEAD's object.

**0x005C297A** keeps its declaration-only `NInventory::CCategory` (59 files include engine/CCategory.h; this row needs the destructor's name only). 0x005C2929, 0x005C2954 and 0x005C2086 (account B) are not touched.

Step 6b, other definers of the new names: 0x00675820 and 0x00675980 (`??_G?$CArray`, their row-local `~CArray` frees in place) and 0x00621A20 (`??_GCCategory`) hold differing copies, all at HEAD already and unreferenced; the homes come
first in catalog order. The rest are identical (0x00675B10; 0x005C2739, 0x005C2A8E; five rows of the augmentation unit).

## Comparison

Every row's own function equals its landed one byte for byte with the relocation fields blank; only target names change.

**Tests** keep their local copies under the old names.

## Landing
- Queue subject: `land: three more deleting destructors and vector<CArray<CBodyPartMesh> >::resize take their PDB names, and every caller binds ~vector<CBodyPartMesh>, 6 rows (NE kit NE2_LINK_1B)`
