# C_GUILDWILL_1: three rows of CQ_GuildTrainingWillScript use the class of the shared header

Account C kit (builder CB3). 3 rows: 0x00D5DC50 (constructor), 0x00D5E070 (OnPersist), 0x00D61BB0 (Alloc). It follows C_TABSWITCH_1, which gave the three rows the class's own virtual functions and named this fault as open work.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 7a6fd3d1a1, gated at 5407df39cd.

## 1. What changes, and why

**Problem.** Each row held its own copy of the class. Its member `DummyWizardsVector` (+0x60) was a small local vector without a destructor. So the compiler wrote a deleting destructor (`??_GCQ_GuildTrainingWillScript@NScript@@UAEPAXI@Z`) of 30 bytes that never frees the vector.
Fable.exe has 40 bytes at 0x00D61C00, the landed home. The class table of each object points at this copy, and a link may take any of the four. With the wrong one the game would lose the vector's memory each time the script ends.

**Edit.** The three rows take the class from `engine/CQ_GuildTrainingWillScript.h` and the vector from `stlport/fable_containers.h`; the local class, vector, allocator and size check leave. In 0x00D5DC50 and 0x00D61BB0 the copy equals 0x00D61C00 now (40 bytes, same callees).
0x00D5E070 no longer emits it. This function never destroys a script object: in Fable.exe its only calls are the two of `CPersistContext::Transfer<bool>`, 0x004045C0, and the row makes the same two. Its object held the copy only because the text repeated
the constructor's body, which brought the class table. That line is gone, so the object has neither the table nor a second constructor. Nothing calls 0x00D61C00 directly in Fable.exe: the only reference is slot 0 of the class table, at 0x012D1038, and the objects of 0x00D5DC50 and 0x00D61BB0 have that slot by its name. `VT_GONE.tsv` names 0x00D5DC50 as the row that still emits the two class tables, that of the class and that of its base `CLevelScriptBase<CQ_SunnyvaleMasterData>`.

**Header.** `engine/CQ_GuildTrainingWillScript.h`: one switch, `FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_ALLOC`, off by default. It declares `static CScriptBase* __fastcall Alloc(CScriptDataBase*, CGameScriptInterfaceBase&)` (0x00D61BB0, both PDBs). All rows that see the header were preprocessed before and after: of 5, only 0x00D61BB0, which sets the switch, differs.

**Switches in the rows**, all landed before:
- `FABLE_RETAIL_CQ_GUILDTRAININGWILLSCRIPT_IMPLICIT_DTOR_PASS33`: the class with its constructor and virtual functions declared and no destructor line, as in retail.
- `FABLE_RETAIL_STLP_VECTOR` and `FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE`: the STLport vector; its destructor is called, not expanded, as at 0x00D61C06 (`call 0x008AC970`).
- `FABLE_RETAIL_BASE_OBJECT`, `FABLE_RETAIL_CCHARSTRING`, `FABLE_RETAIL_NSCRIPT`, `FABLE_RETAIL_CLEVELSCRIPTBASE`: the base classes that the header needs.

**Comments.** In each row the comment lines that described the local class name the header instead. The `// Leaf:` lines stay. No name changes.

## 2. Evidence

- 0x00D61C00 in Fable.exe: `lea ecx,[esi+60h]; call 0x008AC970; mov ecx,esi; call ~CScriptBase; test byte ptr [esp+8],1`. The first call is the vector's destructor.
- The row's own function: bytes and called names equal to HEAD in all three rows.
- Checks before the gate, with the kit applied at 1c76f0522a: pre-check PASS; step 4: 3 of 3 rows; step 4c: 9 references, 0 BAD; step 4d: 3 rows, 0 differ; step 6b: exit code 0, 0 clashes.
- Class tables, gate step 6: 2 OK, 1 BETTER. BETTER is 0x00D5E070, whose two tables are gone (`VT_GONE.tsv`).
- Behaviour tests, `logs/kit_tests.log`: 3 rows, 0 not PASS.

## 3. Counts by list entry

- 3 used copies that differed from 0x00D61C00: 2 equal it now, 1 is gone. They were named as open work in the README of C_TABSWITCH_1; `USED_COPIES.tsv` does not list them.

## 4. Not checked, and left out

- The other 15 landed rows whose source names the class were compiled as well. None holds a used copy of this class that differs. Used copies of other classes that differ there, all as at HEAD, belong to other kits: `??1CSpawnedFuncBase@@UAE@XZ` in 0x00D5E020 and 0x00D5DCA0, `??_GCScriptThing@@UAEPAXI@Z` in 0x00D5DFD0, and in 0x00D5E0C0 two of CScriptGameResourceObjectMovieBase, two of the actor map and `?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z`. They are open work.
- The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: three rows of CQ_GuildTrainingWillScript use the class of the shared header (C_GUILDWILL_1)`
- Body: `The constructor, OnPersist and Alloc of CQ_GuildTrainingWillScript held their own copy of the class, with a vector that has no destructor. The deleting destructor in their class tables therefore never freed the vector. They take the class from engine/CQ_GuildTrainingWillScript.h and the STLport vector from the shared header, and the copies equal 0x00D61C00. One add-only declaration in the header.`
