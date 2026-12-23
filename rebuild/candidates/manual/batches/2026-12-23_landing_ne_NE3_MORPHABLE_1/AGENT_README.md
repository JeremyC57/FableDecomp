# NE3_MORPHABLE_1: the container object inside every libpk list is PKCTRMorphable, no longer CPixelShaderData; its callers and its base class stand on the shared headers

Built at 4be431e2de with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known.

**Why.** The table 0x012B2DEC stood as ??_7CPixelShaderData@@6B@ and the destructor 0x00C17B10 as ??1CPixelShaderData@@QAE@XZ, propagated labels. The engine has a real CPixelShaderData, table 0x0129D58C (RTTI), whose landed units emit the same table name. In a plain link both tables would have shared one name.

**The five functions**, all in libpk/PKCTRMorphable.h and libpk/PKCTRList.h now:
- 0x00C17B10 PKCTRMorphable's destructor (was ??1CPixelShaderData@@QAE@XZ; its callers used three more names)
- 0x00C185B0 PKCTRMorphable's constructor (was ??0CMorphableNode_00c185b0@@QAE@J@Z; its callers used five more names)
- 0x00C18A20 its scalar deleting destructor, slot 14 (was a hand-written function of CPixelShaderData)
- 0x00C17AD0 the empty destructor of the container interface PKCContainer_00c17b70 (was ??1T@@QAE@XZ)
- 0x00C17AF0 the interface's scalar deleting destructor, slot 14 of its table 0x012B2DB0 (was ??_GCVtable_012b2db0)
The table 0x012B2DEC has 15 slots; 14 were landed as PKCTRMorphable before this kit, and slot 14 is 0x00C18A20. The constructor logs as ".\PKCTRMorphable.cpp(12)". Both tables as the new units emit them hold retail's 15 entries (compared entry by entry, 60 bytes each).

**Callers.** 28 functions built or destroyed the object through local models. They use the header now: constructor 0x00C185B0, destructor 0x00C17B10, one name each. Their own class names stay as they are; those belong to the list families' kits that follow. Seven constructors that take one word are declared with `void*` and pass it on as `(long)argument`.

**Is the CPixelShaderData pair closed?** Yes. Counted over the symbols of every landed object, functions with their unwind funclets:
- ??_7CPixelShaderData@@6B@: four objects before, three after: 0x00A5EC10, 0x00A5EC40 and 0x00A5ED00. In all three it means 0x0129D58C, the engine's table, and no other code in Fable.exe refers to that address.
- ??1CPixelShaderData@@QAE@XZ: one object before (0x00C17B10), none after. The engine's destructor 0x00A5EC10 has another spelling, ??1CPixelShaderData@@EAE@XZ.
- ?Dtor@CPixelShaderData@@QAEXXZ (one more name for 0x00C17B10) and ?ScalarDeletingDestructor@CPixelShaderData@@QAEPAXI@Z: one object before (0x00C18A20), none after.
- Fable.exe has two references to 0x012B2DEC, in 0x00C17B10 and 0x00C185B0. Both units name it ??_7PKCTRMorphable@@6B@ now.

**Headers.** No other includer's text changes.
- The opt-in FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT makes the 14 slots pure and the destructor inline, for the units that emit the interface's table. Before, 0x00C19250 and 0x00C19660 emitted that table with 14 references to functions that exist nowhere; retail has _purecall there. Both use the opt-in now.
- libpk/PKCTRList.h has an opt-out, FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY, that leaves only the container interface. Four rows need it because they model CTypedListBase themselves: 0x00C09B70, 0x00C0A610, 0x00C10400 and 0x00C104F0. It goes away with the kit of the CListItem family, which ports them.
- libpk/PKCTRArray.h declares the array's constructor behind FABLE_RETAIL_PKCTRARRAY_CTOR, in the spelling PKCTRMorphable::MorphToArray 0x00C18870 already binds.

**HOME_CHANGE.tsv: 0x00C17AD0**, NODUPLICATES to ANY. The destructor is written in the header with an empty body, and every unit that needs it emits a pick-any copy. Retail inlines it in 0x00C17AF0, 0x00C17B10, 0x00C19250 and 0x00C32BF0, and only unwind funclets jump to 0x00C17AD0. A strong copy would clash with the ones 0x00C19250 and 0x00C19660 emitted already. Agreed by the coordinator on 2026-12-23 (dcca8461b7).

**Thin rows.** 0x00C17AD0, 0x00C17AF0 and 0x00C18A20 are Option S thin rows of 0x00C17B10, whose unit emits them; they take its flag `/EHsc` (CATALOG_EDITS.tsv).

**Names.** libpk has no PDB or RTTI, so the five names are descriptive (DESCRIPTIVE.tsv).

**Tests.** The tests of the five functions run the rows' own code; two of them only printed PASS before. 29 wrong bodies were tried and none passes (logs/mutants.log). The callers' tests are unchanged.

**Left open, on purpose.** 0x00C32BF0, the array's destructor, still gives the table 0x012B2DB0 a second name, and the constructors of the tree and the array, 0x00C194F0 and 0x00C32BA0, are bound here by their header names while their own rows have others. The next kit, NE3_CONTAINERS_1, takes these three.

**Tracker.** Nine moves: to agree_descriptive 0x00C17B10, 0x00C185B0, 0x00C18A20 and the table 0x012B2DEC; to agree_std the five unwind funclets of the first two. 0x00C17AD0 and 0x00C17AF0 stay stand-ins in the tracker, because the class name PKCContainer_00c17b70 holds an address.

## Landing
- Queue subject: `land: the container inside every libpk list is PKCTRMorphable, not CPixelShaderData, with its 28 callers (NE3_MORPHABLE_1)`
- Body: `The table 0x012B2DEC and the destructor 0x00C17B10 shared their names with a class of the engine that has its own. The table of the container interface is emitted as retail has it.`
