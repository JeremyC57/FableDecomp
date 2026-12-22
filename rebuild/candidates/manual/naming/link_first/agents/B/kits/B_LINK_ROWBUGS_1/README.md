# B_LINK_ROWBUGS_1: rows that matched retail's bytes but named the wrong library function, and the wrong copies beside them

Account B link-first kit (B7), from `naming/link_first/LINK_ROWBUGS.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_LINK_ROWBUGS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 1f54502604. Gated at 1e85c9b4f4.

**Problem.** The byte comparison masks relocations, so a row can match retail and still name another import or another callee. A link does not report it, and the built game behaves differently.

**Retail targets, read from Fable.exe (import directory and call operands), not from the sheet.**

| Object changed | Place in retail | Retail target | HEAD named | Now |
|---|---|---|---|---|
| 0x0055D180 CTCPhotojournalCapture::TakeQuickScreenshot | 0x0055D1CF call [0x0143FE18] | KERNEL32!GetSystemTime | GetLocalTime | GetSystemTime |
| 0x00401296 __onexit | 0x0040129F jmp [0x01440170] | MSVCR71!_onexit | CrtOnExit (made up) | _onexit |
| 0x00401296 | 0x0143E9A0, 0x0143E990 | `___onexitbegin`, `___onexitend` (msvcrt.lib atonexit.obj; bound so by 0x00401067) | DAT_ names | the library's |
| 0x00C0CE50 CString::Replace | 0x00C0CEC5, 0x00C0D017, 0x00C0D07B [0x0143FFDC] | MSVCR71!_mbsstr | strstr (its slot is 0x0144010C) | _mbsstr |
| 0x00C48F80 (its unwind funclet 0x01215A30) | 0x01215A34 | 0x00BFEB1C = MSVCR71 `operator delete[]` | operator delete | operator delete[] |
| 0x00C4D340 (its unwind funclet 0x012160A0) | 0x012160A4 | 0x00C33100 = `??3CCodaObjectBase@@SAXPAX@Z` | operator delete | the root class's own |
| 0x00C591F0 (its copy of 0x00C59250) | 0x00C59260 | 0x00C3C370 = `_CodaFree` | operator delete | CodaFree through the class operator delete |
| 0x00AB3810 CVertexStreamFormat::AddDataElement | 0x00AB3857 | 0x00AB4150, whose only callees are malloc and free (0x00AB4184, 0x00AB4234) | its copy of 0x00AB4150 threw std::bad_alloc | the copy is 0x00AB4150's |

**Notes per row.**
- 0x00C48F80, 0x00C4D340: the funclet rows 0x01215A30 and 0x012160A0 include these files and follow them; their files do not change. Retail's import directory has no `??0exception@@QAE@ABQBD@Z` and no `?what@exception@@UBEPBDXZ`.
- 0x00C59250 is right at HEAD and is not edited: the wrong copy was in the object of 0x00C591F0. It gets its missing self_symbols.tsv line, `??_GCMixBuffer@@UAEPAXI@Z`, so that the copy has a home to be compared with.
- 0x00AB3810 is on engine/CVertexStreamFormat.h with the existing opt-in FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE; its local class, vector and exception are gone.
- 0x00C4D340 takes the root class from engine/CCodaObjectBase.h; operator new is then CodaMalloc 0x00C3C360 by its landed name.
- 0x00C591F0 keeps its local class and gets the root's operator delete as a member (engine/CodaMemory.h). Deriving from the shared root would emit a second vftable, ??_7CCodaObjectBase, whose class has no RTTI.

**Left out of the sheet's list.** 0x00C16F00 / 0x00C174A0 (kit B_LINK_ROWBUGS_2); 0x004012CE, 0x00401312 (the library member replaces them); 0x00C3C840, 0x00C56370 (another kit); 0x0092E3E0 / 0x0092E7E0 / 0x0092E810 (kit B_LINK_ROWBUGS_2); 0x00CA6F90 / 0x00CB0C10 (kit B_TIMESETEVENT_1).
0x00C13840, 0x00C138F0, 0x00C28870 are confirmed, not edited: their objects at HEAD import no c_str, and their copies of logic_error::what are IDENTICAL to 0x00C109A0.

**Copies.** `logs/ALLCOPIES.txt`: 3 copies of landed homes change against HEAD (`operator delete` of the root class in 0x00C4D340, the deleting destructor in 0x00C591F0, the growth function in 0x00AB3810), all 3 are IDENTICAL to the home (bytes, relocation names, selection).
No header edit, no home changes its selection.

**Tests.** 0x00401296's test defines the import slot and the two table ends by their real names. The other tests are unchanged.

**EXPECTED_MOVES (4).**
- split_unknown to agree_unverified: 0x0143E990, 0x0143E9A0.
- split_unknown to agree_std: 0x0143FE18, 0x0143FFDC.
Nothing gets worse.

## Landing

- Queue subject: land: B_LINK_ROWBUGS_1, rows that named the wrong library function (GetLocalTime for GetSystemTime, strstr for _mbsstr, delete for delete[]) name retail's, 7 rows
- Body: 7 rows, no header edit, no order with other kits. The leaves keep retail's bytes; what changes is the name of the import or callee, and two wrong copies beside the rows.
