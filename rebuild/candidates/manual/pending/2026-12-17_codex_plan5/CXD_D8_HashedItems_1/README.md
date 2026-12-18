# CXD_D8_HashedItems_1

Base: 21d93e7749399962223f5351d908871f5f294d44

Twenty-six decisions across 38 records. Ten dependent unwind records and two blocked constructors. Pending check passed against 252 ledger lines. Kit reservation check passed. Scanning 42 addresses also found parked D4 wrappers 00c1feb0 and 00c202d0. Decisions only. No staged changes, header claims, builds or measured moves.

## Evidence

The twelve-case CFactory::Create at 00c1efc0 is covered by KeyedItems. Its low-byte 2 cases extract a hash through source slot 1. Its low-byte 3 cases take the name from slot 2 and the hash from slot 1. The shared declaration of CNamedItem in libpk/CItem.h and its user at 00c1eee0 identify this as a const CString reference and an unsigned long. Copy constructor 00c0dab0 initializes the retained string at +10h for CNamedItem and +18h for the three larger named items. Each extended named item first installs the hash base table and then its final table.

As in KeyedItems, an item's slot 5 yields a table. The subevent and variation queries at 00c19850 and 00c198c0 use table slots 5 and 4. The stored table at +8 is a single entry for constructor 00c35170, one row of variations for 00c34aa0, several single-entry rows for 00c34b30 and nested rows for 00c34dd0. The derived names retain those distinctions. Their nine-slot vtables share hash-base Attach and Detach at slots 6 and 7 and override validation at slot 3. The actual addresses and bases are in DECISIONS.tsv. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Retain the established single-entry constructor names. The truth-owned unwind at 012126e0 blocks 00c1f640 and 012129d0 and 012129d8 block 00c20230. No alternate spelling is proposed. The parked wrappers reach the corresponding destructors 00c1fea0 and 00c202f0.
- Coordinate the shared libpk/CItem.h declarations with KeyedItems and the root item destructor group. Include the factory when porting the three two-argument named constructors, all base and derived vtable emitters and their tests. The 00c20230 constructor was transferred with order 1046. The shared constructors at 00c1fa20 and 00c1fcc0 remain unchanged.

## Additional address references

- 00c1fab0  `?Validate@CHashedVariationItem@@UAEXXZ`  
  one-source:012b3528 slot 3. Invokes Validate through slot 9 of the variation table obtained from item slot 5.
- 00c1fac0  `?Attach@CHashedVariationItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3528 and 012b3594 slot 6. Adds the hash or named item to the dispatcher name index at +10h through slot 9.
- 00c1fae0  `?Detach@CHashedVariationItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3528 and 012b3594 slot 7. Removes the hash or named item from the dispatcher name index through slot 8.
- 00c1fb00  `??0CHashedSubEventItem@@QAE@K@Z`  
  one-source:00c1efc0 case 10202h. Stores the hash at +4, installs 012b354c and constructs the one-entry-per-row table via 00c34b30 at +8.
- 00c1fb90  `?Validate@CHashedSubEventItem@@UAEXXZ`  
  one-source:012b354c slot 3. Invokes Validate through slot 9 of the subevent table obtained from item slot 5.
- 00c1fba0  `?Attach@CHashedSubEventItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b354c and 012b35b8 slot 6. Adds the hash or named item to the dispatcher name index through slot 9.
- 00c1fbc0  `?Detach@CHashedSubEventItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b354c and 012b35b8 slot 7. Removes the hash or named item from the dispatcher name index through slot 8.
- 00c1fbe0  `??0CHashedGridItem@@QAE@K@Z`  
  one-source:00c1efc0 case 20202h. Stores the hash at +4, installs 012b3570 and constructs the nested row table via 00c34dd0 at +8.
- 00c1fc70  `?Validate@CHashedGridItem@@UAEXXZ`  
  one-source:012b3570 slot 3. Invokes Validate through slot 9 of the grid table obtained from item slot 5.
- 00c1fc80  `?Attach@CHashedGridItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3570 and 012b35dc slot 6. Adds the hash or named item to the dispatcher name index through slot 9.
- 00c1fca0  `?Detach@CHashedGridItem@@UAEXPAUCItemDispatcher@@@Z`  
  one-source:012b3570 and 012b35dc slot 7. Removes the hash or named item from the dispatcher name index through slot 8.
- 00c1fd50  `?Validate@CNamedVariationItem@@UAEXXZ`  
  one-source:012b3594 slot 3. Named variation item validates its slot 5 table via table slot 9. The attach and detach slots are inherited from the hash base.
- 00c1fd60  `??0CNamedSubEventItem@@QAE@ABVCString@@K@Z`  
  one-source:00c1efc0 case 10203h. Builds the hash base with table 012b354c, switches to 012b35b8 and copy-constructs the retained string at +18h via 00c0dab0.
- 00c1fdf0  `?Validate@CNamedSubEventItem@@UAEXXZ`  
  one-source:012b35b8 slot 3. Named subevent item validates its slot 5 table via table slot 9. The attach and detach slots are inherited from the hash base.
- 00c1fe00  `??0CNamedGridItem@@QAE@ABVCString@@K@Z`  
  one-source:00c1efc0 case 20203h. Builds the hash base with table 012b3570, switches to 012b35dc and copy-constructs the retained string at +18h via 00c0dab0.
- 00c1fe90  `?Validate@CNamedGridItem@@UAEXXZ`  
  one-source:012b35dc slot 3. Named grid item validates its slot 5 table via table slot 9. The attach and detach slots are inherited from the hash base.
- 012b3528  `??_7CHashedVariationItem@@6B@`  
  one-source:00c1fa20 and 00c1fcc0. Both constructors install this base. Slots 3, 6 and 7 point to 00c1fab0, 00c1fac0 and 00c1fae0.
- 012b354c  `??_7CHashedSubEventItem@@6B@`  
  one-source:00c1fb00 and 00c1fd60. Both constructors install this base. Slots 3, 6 and 7 point to 00c1fb90, 00c1fba0 and 00c1fbc0.
- 012b3570  `??_7CHashedGridItem@@6B@`  
  one-source:00c1fbe0 and 00c1fe00. Both constructors install this base. Slots 3, 6 and 7 point to 00c1fc70, 00c1fc80 and 00c1fca0.
- 012b3594  `??_7CNamedVariationItem@@6B@`  
  one-source:00c1fcc0 and 012b3528. Derived table changes slots 2, 3, 4 and 8 for retained text while keeping the variation base list operations.
- 012b35b8  `??_7CNamedSubEventItem@@6B@`  
  one-source:00c1fd60 and 012b354c. Derived table changes slots 2, 3, 4 and 8 for retained text while keeping the subevent base list operations.
- 012b35dc  `??_7CNamedGridItem@@6B@`  
  one-source:00c1fe00 and 012b3570. Derived table changes slots 2, 3, 4 and 8 for retained text while keeping the grid base list operations.
