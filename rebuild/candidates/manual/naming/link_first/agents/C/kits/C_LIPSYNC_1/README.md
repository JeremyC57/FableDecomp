# C_LIPSYNC_1: nine rows of the lip-sync vector use one shared class, CLipSyncPhonemeSample

Account C link-first kit, 9 rows. Asked for by account A when it read the lane's earlier kits. No name and no byte changes.

**Problem.** Nine rows of 0x00A4xxxx work on CLipSyncPhonemeSample, and each wrote the class itself: five also wrote CCharString again, three wrote parts of STLport's vector and its helpers, 0x00A49CE0 had a counted pointer of its own, and 0x00A49BC0 gave the members names that are not in the PDB (`Name`, `Value`, `Object` of a `CCountedObject`).

**What changes.** A new shared header, engine/CLipSyncPhonemeSample.h, has the class once. The type record of Ego_r.pdb gives 16 bytes, `Symbol`, `ID` and `SampleFrame`; Ego_r.pdb and FableWin.pdb both have the methods. The nine rows include it, with the shared CCharString, CCountedPointer and STLport headers.

| Row | Function | Source now |
|---|---|---|
| 0x00A48B50 | `CLipSyncPhonemeSample::WriteToFile` | the class from the header; the stream classes stay as they were |
| 0x00A49B70 | `std::_Construct` | explicit instantiation, as before |
| 0x00A49BC0 | `std::__uninitialized_copy` | explicit instantiation, as before |
| 0x00A49C10 | `std::__uninitialized_fill_n` | explicit instantiation, as before |
| 0x00A49CE0 | `CLipSyncPhonemeSample::operator=` | three member assignments in place of the written-out counted pointer |
| 0x00A49E00 | `std::__copy` | explicit instantiation of the shared header, its own copy of the template is gone |
| 0x00A4A2A0 | `std::__destroy_aux` | explicit instantiation, as before |
| 0x00A4AC60 | `vector::_M_insert_overflow` | explicit instantiation of the shared header, its own vector is gone |
| 0x00A4AE00 | `vector::push_back` | explicit instantiation of the shared header, its own vector is gone |

**The assignment.** Both PDBs flag `operator=` as made by the compiler (0x103), like the copy constructor and the destructor. 0x00A49CE0 defines it, so the header declares it for that row only, behind `FABLE_RETAIL_CLIPSYNCPHONEMESAMPLE_ASSIGN`; every other user gets the compiler's own, as retail has it inline in 0x00A49E00. Whether the row can become the compiler's form too is open work: it needs a unit that emits it.

**Comments.** Three rows named their helpers by old stand-in names or by a wrong catalog label (`pair<long, CCompositeSurfaceInfo>`); these sentences are corrected or gone.

**New header.** It is new, so no other row can change. For the build one local commit held this one file, because the builder reads headers from the commit; it was never pushed and is dropped. Pre-check and gate ran on plain FullDecomp-C.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Copies.** Every other function in the nine objects that has a home, used or not, equals its home. NONAME lines for the kit's own rows: none.
- **Copies outside the kit (step 6b).** None.
- **Tests.** The tests are unchanged, models of their own. All nine pass.
- **Local models.** local_models.py: 9 row sources, no new model.

**Names closed.** EXPECTED_MOVES.tsv: no moves. No name of A's wait list.

**LEFT.tsv.** Empty: nothing was left out.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 741a1eb7e9; stage sha 488ee27a2864c5236cadfa1488bfb982308be0b5.

## Landing

- Queue subject: land: nine rows of the lip-sync vector use one shared class, CLipSyncPhonemeSample
- Body: no name and no byte changes. A new header engine/CLipSyncPhonemeSample.h (type records of Ego_r.pdb and FableWin.pdb) takes the place of nine local copies of the class; three local copies of STLport's vector parts and five of CCharString go with them.
