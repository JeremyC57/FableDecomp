# PKCTR
## Name
- 00c32160 ?FindValueIndex@PKCTRArray@@QBEHPBVCTypedListBase@@PBXPAH@Z: DESCRIPTIVE (libpk is in no PDB). The callers assert with ".\PKCTRArray.cpp" (read); the body is a binary search by value through the comparator slots of the typed list (read). The present class CSortedPtrArray is invented. descriptive_names line in tables.tsv.
- Twin 00c32220 (FindKeyIndex) uses comparator slots 2 and 3, this one the value slots.
## Shape: Option S unit, one text
- Owner 00c32160: sr/SR11/recipes/pk_00c32160.cpp holds the whole unit on libpk/PKCTRArray.h (landed). It stays strong.
- Thin rows 00c322e0 (Remove), 00c32470 (Find), 00c32cd0 (Add): own Leaf line plus `#include` of the owner's file. The three pk_<addr>.cpp recipes are the same text with another Leaf: all four graded RELOCATION_MATCH. /EHsc as in the recipes.
## Settled
- Why a unit: the callers keep registers across the call, which VC7.1 does only when the callee stands earlier in the same source.
- The old blocker, kit CX_D8_PKCTROperations_1, has landed (claims file).
- Funclets 012141e0 012141e8 include 00c322e0, 012142a2 012142aa 012142b2 include 00c32cd0: carry them in the kit as includers and regrade.
- Parents first: before the build list the strong copies of other landed rows in the owner object. The source shows only the four functions of the unit.
- First Option S kits get a look by A before queueing. All rows are claimed by B; no other sheet touches them.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile the owner and the three thin rows in the include form; the same text matched as four full recipes)
