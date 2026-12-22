# LEVELFILES

## Names
- Element: CLevelLoader::CObject::CLevelFiles (28 bytes, both PDBs). STLport templates over it.
- 00518b80 std::_Destroy<CLevelFiles*>; 006c2b10 std::__copy<const CLevelFiles*, CLevelFiles*, int>; 006c2aa0 std::__uninitialized_copy<const CLevelFiles*, CLevelFiles*>. Source: vector::operator= copies from a const vector (STLport _vector.c); the shared-header port of 006c2d40 emits all three byte-equal under these names (SR4 NAME_FIXES.tsv).
- 006c2d40 vector<CLevelFiles>::operator= and 0050f980 ~CLevelFiles: right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00518b80 (recipe that graded: /opt/fable_lane/p9_b5/handoff_LEVELFILES/src/00518b80.cpp): use the recipe.
- 006c2d40 (recipe that graded: /opt/fable_lane/p9_b5/handoff_LEVELFILES/src/006c2d40.cpp): use the recipe.
- 006c2b10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LEVELFILES/src/006c2b10.cpp): replace the whole file body by one explicit instantiation with a const source range. Only the source pointer types in the name change. [no claim line yet: claim it]
- 0050f980 (draft, NOT compiled: /opt/fable_lane/sr/sheets/LEVELFILES/src/0050f980.cpp): replace the row-local classes by engine/CLevelLoader.h with FABLE_RETAIL_CLEVELFILES_IMPLICIT and a harness that calls the destructor. The home becomes the compiler-generated, pick-any destructor, as 00500540 already emits it. [no claim line yet: claim it]

## Headers
- No header edit.

## Settled: do not decide again
- 0050f980 is not a rule 3 change: ~CLevelFiles is compiler-generated in Ego_r.pdb and FableWin.pdb (read with tpi_flags.py), the class has no vtable, the name is right. Cite the four conditions of the owner decision of 2026-12-19.
- If the 0050f980 harness gives a short body with the member destructors as calls, use `delete[] p` as harness (B_STRONG_1 needed that for 006b5b00). If it does not match at all: leave it strong, and drop FABLE_RETAIL_CLEVELFILES_IMPLICIT from 00518b80 and 006c2d40 (the header then declares the destructor, no copy is emitted). Both routes are allowed.
- 006c2d40 is not on A's list, 006c2aa0 is. At HEAD 006c2d40 already binds 006c2aa0 under a made-up name, so binding it under the right one makes nothing worse, and it is clean once A's row has taken the name.

## Read or inferred
- Read: sources, recipes, trial objects (names and relocations), type records of both PDBs, indexes.
- 00518b80 and 006c2d40 graded RELOCATION_MATCH, 0 differing copies (4 at HEAD in 006c2d40). In the object of 006c2d40, ~CLevelFiles (129 bytes), operator= (194) and __copy with the const source (71) have the retail bytes of 0050f980, 006c2940 and 006c2b10 (read from the object). The drafts use the opt-ins of that recipe. Inferred: that they emit the same alone.

STATUS: READY TO TRY (compile 006c2b10 and 0050f980 from src/; main tells A the name of 006c2aa0)

NOTE from main, 2026-12-22 06:15: A released 006c2aa0 to B. It IS edited in this kit: explicit instantiation under the const name above, landing together with its caller 006c2d40. The lines "HELD BY ACCOUNT A" in this sheet no longer hold.
STATUS: READY TO TRY (compile 006c2aa0, 006c2b10 and 0050f980; 006c2aa0 has no recipe yet)
