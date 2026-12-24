TITLE='NROWS landed rows of libpk use the shared classes of the library'
PROBLEM='Two item constructors and the constructor and destructor of the ambient emitter had local classes with address names, such as `CVtable_012b3498`, `CMember_00c35170` and `CArray_00c44eb0`. The functions they call are landed under other names, so the links stayed open.'
ITEMS=['**0x00C1F720 is the constructor of `CKeyedItem`**, `??0CKeyedItem@@QAE@J@Z`. It stores the table 0x012B3498, which is the table of `CKeyedItem` in libpk/CItem.h; `CItemAction::CItemAction` 0x00C1EE60 calls it by that name. The name at HEAD was `CVtable_012b3498`. libpk has no PDB, so the name has a line in DESCRIPTIVE.tsv.',
'**0x00C1F640 `CHashedItem::CHashedItem` and 0x00C1F720 use libpk/CItem.h.** Their member at +8 is `CSingleItemTable`, whose constructor 0x00C35170 they now call by its landed name. Their unwind functions call `~CItem` 0x00C1ED80 as a virtual destructor, as that row has it.',
'**The constructor 0x00C44EB0 and the destructor 0x00C44F80 of `CAmbientEmitter` use libpk/PKCTRRedblackTree.h**, which holds the class already. They now name `CPKArray` 0x00C61B90 and 0x00C61BD0, the node pool 0x00C23C10, the tree 0x00C194F0 and the event list 0x00C45660 as the landed rows do.',
'**Thirteen rows are thin rows of these four units.** They hold one unwind function each and include the unit; only the names in the unit change.']
DIRECTION='No PDB covers libpk, so no name could be compared.'
SIGS='No PDB has a function of libpk, so there was nothing to compare.'
OPEN='`CFactory::Create` 0x00C1EFC0 calls 0x00C1F640 and 0x00C1F720 by made-up names (`CFactoryProduct_10102` and `CFactoryProduct_10101`). The two list classes of the emitter keep their address names `CVtable_012b7ca0` and `CVtable_012b7ce8`.'
SUBJECT='NROWS rows of libpk use the shared classes of the library'
BODY='The constructors of two item classes and the constructor and destructor of the ambient emitter had local classes with address names. They use the shared libpk headers now, so their calls name the landed functions. One constructor is that of CKeyedItem. No shared header changes.'
