# C_CARDPOS_1: vector<CCardPositionsDef>::_M_fill_insert on the shared headers

Account C link-first kit, one row, 0x004F9DF8, no header, no name. The row leaves its own STLport and its own CCardPositionsDef and uses stlport/fable_containers.h and engine/CCardPositionsDef.h.

**On top.**

- **One differing copy stays, by the owner's answer for this address only.** The object writes its own deleting destructor of CCardPositionsDef (`??_GCCardPositionsDef@@UAEPAXI@Z`), 28 bytes, where the home 0x004EBE96 has 38. The question was "may 0x004F9DF8 land with its one differing cleanup copy, as an exception for this address only?", the answer, word for word: "as long as it matches the way retail did it". It is no general permission for differing copies. What was compared with Fable.exe is below, under "The copy".
- **The gate needs A's line in slot_copy.tsv** (rebuild/oracles is A's): table 0x012439DC, slot 0, home 0x004EBE96, unit 0x004F9DF8, sha1 114e3201d1f169108cc3c7945ecd82d9f21cdd31. Without it step 6b stops, and it is not to be passed in another way.
- **The order of the two objects must stay:** in link_order.txt 0x004EBE96 stands before 0x004F9DF8. The other way round the linker would keep the 28 bytes.
- At HEAD the row writes the same copy with 31 bytes, but its class table is its own and only its own code reads it.

## What was wrong

The row had an STLport and a CCardPositionsDef of its own, with a table of its own making. With the shared class the object writes the real table 0x012439DC, whose 25 slots have the functions of Fable.exe.

## The copy

- **The row itself equals Fable.exe,** 362 bytes. It calls ~CCardPositionsDef 0x004F9CFC at 0x004F9F3B, as Fable.exe does.
- **Fable.exe has both forms.** 0x004EBE96 expands the destructor (it calls ~vector<C2DVector> 0x00440D60 for the member at +0x3C and then ~CParentDefClassBase 0x00430300). 0x004F9CFC is the destructor as a function; it is called at 0x004F9CD0 (in 0x004F9C07) and at 0x004F9F3B (in this row). The one place found that expands it is 0x004EBE96; a destructor that frees the pointer at +0x3C in place looks the same for every class with a vector there, so such places were not counted.
- **Which one the program gets.** Two trial links (logs/control/cardlink): with the object of 0x004EBE96 first, slot 0 of the table goes to its 38 bytes, as in Fable.exe, and the 28 bytes are not in the program. With this row's object first the 28 bytes would win.
- **Why the object writes the short form.** The compiler expands the destructor in the deleting destructor or calls it, by its size against the inline limit of the file. In 0x004F9DF8 it has to be called, so in the same file the deleting destructor calls it too.
- Cures tried for 0x004F9DF8 0x004EBE96: /d2inlS<N> for this row: with N up to 10 the row is right and the copy is short; with N = 13 the row expands the destructor at 0x004F9F3B and is wrong, and the copy is still short; only with N = 16 the copy expands it too, and then with the free of ~vector in place, which is not the home. N = 11 and 12 were not listed. With ~vector<C2DVector> only declared the copy is right from N = 10 on, but the row expands the destructor from N = 7 on. No N gives both. In the file of 0x004EBE96 one more function that destroys a local is enough to turn its deleting destructor into the short form, up to N = 9.
- **Not provable:** what the copy looked like that the object of 0x004F9DF8 wrote for Fable.exe. The linker dropped it. That it was the short one follows from the compiler, not from a byte of Fable.exe.

## Names

No name changes. No PDB lists `vector<CCardPositionsDef>::_M_fill_insert`, because the PDB builds use another STL; the name is STLport 4.6's.

## Tests

- **0x004F9DF8 has a new test that links the row's object.** At HEAD it was a model. It inserts with room (more and fewer elements behind the position than new ones, an element of the vector itself as x) and without room, where the growing function gets the arguments. Each definition and each block that is made for the copy of x is given back exactly once.
- **Control.** In the object one instruction at a time was changed and the test linked with it: 32 changed objects, 31 fail. The one that passes only has a larger stack frame.

## Proof

- **Bytes.** The row equals Fable.exe over its whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the row uses.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the object of the row): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- The copy above: it can only go when one spelling of the class gives both forms in one file.

## Landing

- Queue subject: land: the fill insert of CCardPositionsDef's vector uses the shared class
- Body: 0x004F9DF8 leaves its own STLport and its own CCardPositionsDef. Its object writes the real table 0x012439DC and one shorter copy of the deleting destructor, which the linker drops as long as 0x004EBE96 stands first (the owner's answer for this address only).
