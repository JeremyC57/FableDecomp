# INVENT
## Name
- 00582027 ?GetQuickAccessNextFreeSlot@CTCInventory@@QBEJJ@Z: Ego_r.pdb 0x005EF134, FableWin.pdb 0x0212F347 (read). Self right, stays strong.
## Shape: Option S unit, one text
- Owner 00582027: sr/SR11/recipes/in_00582027.cpp holds both functions: size mode for the home, then y off for OnItemAdded.
- Thin row 0058509f (OnItemAdded): own Leaf line plus `#include` of the owner's file. in_0058509f.cpp is the same text with another Leaf; both graded RELOCATION_MATCH. Its call changes from QAE to the QBE name.
## Settled
- The body uses begin()[i] on purpose: operator[] would add a differing copy of 0040f220.
- 006ac430 and 006ac690 bind the home right; 00589c55 00590d32 00594cd2 bind 0058509f right.
- Parents first: the owner's source holds only these two functions; list its strong copies before the build.
- First Option S kits get a look by A before queueing. Claimed by B; no other sheet touches these rows.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile 0058509f in the include form; the same text matched as a full recipe)
