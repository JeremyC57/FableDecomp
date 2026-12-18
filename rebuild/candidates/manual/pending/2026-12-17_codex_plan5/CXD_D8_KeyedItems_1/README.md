# CXD_D8_KeyedItems_1

Base: 716b4e2d86bd5c8c8e98cf4e3ef815a87dbf52e5

Twenty-two decisions and seven dependent unwind records. Pending check passed against 226 ledger lines. Kit reservation check passed. Scanning 35 addresses also found four parked D4 deleting wrappers. No source edits, header claims, builds or measured moves.

## Evidence

libpk/CItem.h identifies the id-keyed items by the id stored at +4 and the table at +8. The factory at 00c1efc0 constructs its four numerical cases from source slot 0. The low byte is the key kind. The setters at 00c1f380 and 00c1f3c0 change the next two bytes independently. At 00c1f320 the low byte is combined with these bits for the call to Create. The existing caller spelling uses CItem for the input and result.

The event trigger count routines 00c19850 and 00c198c0 identify table slot 5 as subevent count and slot 4 as variations in a chosen row. The four table constructors 00c35170, 00c34aa0, 00c34b30 and 00c34dd0 install 012b504c, 012b4fbc, 012b4fec and 012b501c respectively. Their bodies identify the single entry, one row of variations, multiple subevents with one variation each, and nested rows. In particular, slot 4 at 00c34b20 returns one while slot 5 at 00c34b50 reads the count. The grid's slot 4 at 00c34df0 reads an inner array's length. The key and table shape together distinguish the concrete names.

The item tables have nine slots. Slot 3 validates the embedded table. Slots 6 and 7 add and remove through dispatcher slots 9 and 8. Slot 8 is the deleting destructor. The four parked wrappers are 00c1fed0, 00c1ff00, 00c1ff70 and 00c1ffe0. DECISIONS.tsv records the concrete mapping. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

Coordinate libpk/CItem.h with HashedItems and the separate item root and table work. The shared 00c1f720 constructor is called by TriggerRefs at 00c1ee60. BankLists identifies CItemDispatcher. Keep 00c1efc0 with all twelve constructor bindings for an eventual source port. This folder alone decides the factory name. Check all class emitters, unwind records and parked deleting wrappers together before landing.

## Additional address references

- 00c1f7e0  `??0CKeyedVariationItem@@QAE@J@Z`  
  one-source:00c1efc0 case 20101h. The factory passes a numerical id. Constructs the single-row table with variable length through 00c34aa0 at +8 and installs 012b34bc.
- 00c1f870  `?Validate@CKeyedVariationItem@@UAEXXZ`  
  one-source:012b34bc slot 3. Obtains the variation table through slot 5 and invokes its slot 9 Validate.
- 00c1f880  `?Attach@CKeyedVariationItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b34bc slot 6. Adds the item to the dispatcher id list through slot 9.
- 00c1f890  `?Detach@CKeyedVariationItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b34bc slot 7. Removes the item from the dispatcher id list through slot 8.
- 00c1f8a0  `??0CKeyedSubEventItem@@QAE@J@Z`  
  one-source:00c1efc0 case 10201h. The factory passes a numerical id. Constructs the multirow table with one entry per row at +8 through 00c34b30 and installs 012b34e0.
- 00c1f930  `?Validate@CKeyedSubEventItem@@UAEXXZ`  
  one-source:012b34e0 slot 3. Obtains the subevent table through slot 5 and invokes its slot 9 Validate.
- 00c1f940  `?Attach@CKeyedSubEventItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b34e0 slot 6. Adds the item to the dispatcher id list through slot 9.
- 00c1f950  `?Detach@CKeyedSubEventItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b34e0 slot 7. Removes the item from the dispatcher id list through slot 8.
- 00c1f960  `??0CKeyedGridItem@@QAE@J@Z`  
  one-source:00c1efc0 case 20201h. The factory passes a numerical id. Constructs the nested row table at +8 through 00c34dd0 and installs 012b3504.
- 00c1f9f0  `?Validate@CKeyedGridItem@@UAEXXZ`  
  one-source:012b3504 slot 3. Obtains the grid table through slot 5 and invokes its slot 9 Validate.
- 00c1fa00  `?Attach@CKeyedGridItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3504 slot 6. Adds the item to the dispatcher id list through slot 9.
- 00c1fa10  `?Detach@CKeyedGridItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3504 slot 7. Removes the item from the dispatcher id list through slot 8.
- 00c1fef0  `??1CKeyedItem@@UAE@XZ`  
  one-source:012b3498 slot 8. Deleting wrapper 00c1fed0 calls this body, which restores the item table base at +8 and item root at +0.
- 00c1ff20  `??1CKeyedVariationItem@@UAE@XZ`  
  one-source:012b34bc slot 8. Deleting wrapper 00c1ff00 calls this destructor of the item with the 012b4fbc table at +8.
- 00c1ff90  `??1CKeyedSubEventItem@@UAE@XZ`  
  one-source:012b34e0 slot 8. Deleting wrapper 00c1ff70 calls this destructor of the item with the 012b4fec table at +8.
- 00c20000  `??1CKeyedGridItem@@UAE@XZ`  
  one-source:012b3504 slot 8. Deleting wrapper 00c1ffe0 calls this destructor of the item with the 012b501c table at +8.
- 012b3498  `??_7CKeyedItem@@6B@`  
  one-source:00c1f720 and libpk/CItem.h. Nine-slot id-keyed item table. The constructor installs it and its last slot points to 00c1fed0.
- 012b34bc  `??_7CKeyedVariationItem@@6B@`  
  one-source:00c1f7e0 and 00c1efc0. Table of factory case 20101h. Slots 3, 6, 7 and 8 are 00c1f870, 00c1f880, 00c1f890 and 00c1ff00.
- 012b34e0  `??_7CKeyedSubEventItem@@6B@`  
  one-source:00c1f8a0 and 00c1efc0. Table of factory case 10201h. Slots 3, 6, 7 and 8 are 00c1f930, 00c1f940, 00c1f950 and 00c1ff70.
- 012b3504  `??_7CKeyedGridItem@@6B@`  
  one-source:00c1f960 and 00c1efc0. Table of factory case 20201h. Slots 3, 6, 7 and 8 are 00c1f9f0, 00c1fa00, 00c1fa10 and 00c1ffe0.
