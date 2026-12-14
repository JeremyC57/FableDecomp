# 005a94bd CTCInventoryTrade::OpenInventory

The packet records no_test as the first hold. Write a self-contained behaviour test (C++03, /Od /W3, no /EHsc, include/ only) that links the row object, with a case for every condition in the row and fixtures for its callees.

| Check | Evidence |
| --- | --- |
| source bytes | 1482 |
| native extent | 1482 |
| nonrelocation differences | 0 |
| coff fields | 72 |
| stock counted fields | 63 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | POOL=3,PRIOR_RECEIPT=1,PRIOR_TU_RECEIPT=1,STRING=6,TREE=61 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 005a94bd_TEST PASS 8192 console trade inventories |
| fixture existing names | 71 |
| fixture registry only | 24 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 1 |
| all matching body split fields | 51 |
| family adjusted split fields | 41 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 3 |
| preexisting matched copy split fields | 0 |
| full verification | VERIFIED WITH 81 LOCAL OWNER UPDATES |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/005a94bd/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

## Console inventory link check

Verified with 81 staged owner updates, 8,192 cases per order, each with 310 exact bodies and 1,961 checked fields. Production owns all 67 retained original fixture names, four unused. 45 auxiliary fixture services. The frozen registry is unchanged. [The full receipt](compatibility/VERIFIED_OWNER_LINKS.json) lists the required inputs. The original no_test hold now has the direct production run and two expanded links. [Supplier checks](compatibility/trade-native-console-production/ORIGINAL_FIXTURE_OWNERS.tsv) confirm no retained calls to the two map lifecycle routines, the slot-zero thunk or the vector destructor. The four unused names include a map constructor with two catalog candidates, 004df86c and 0051b6e0. [All 72 primary fields](compatibility/trade-native-console-production/DIRECT_FIELDS.tsv) resolve to 54 production routines, six fixture data references, six string literals, three references to the pooled float 500 and three CRT frees. No primary call lands in a test. Transitive tests still supply 45 catalogued names and [34 distinct function destinations](compatibility/trade-native-console-production/TEST_FIELD_SUPPLIERS.tsv). Each order has the LNK4078 section attribute warning.

[Both orders](compatibility/trade-native-console-production/NATIVE_BODIES.tsv) include 005a04f7 with all 9,469 bytes and 626 operands checked. The historical 11-byte mismatch is resolved. Enabling existing STLport map index and tree bounds definitions makes key reference lifetimes visible to the compiler. This restored the vtable load order at +0x2a5 and stack use at +0xd37 and +0x1873. [Bounds trials](compatibility/console-map-bounds/BOUNDS.tsv) and [the prior source](compatibility/console-map-bounds/original-11-diff) preserve the failure.

[The 51 original disagreements](compatibility/trade-native-console-production/STAGED_NAMES.tsv) retain the prior and current names. Eight unrelated static candidates were excluded using constructor, string, registration and destructor evidence in [the original wrapper table](compatibility/original-option-static-wrappers/ORIGINAL_WRAPPERS.tsv). The other 43 reach the corrected production names. At 005a94bd +0x242 the global mutable CTCInventoryBase::GetHighlightedItem declaration becomes the protected const NInventory::CTCInventoryBase method. Its caller chain now uses the const NInventory::CCategory method in place of the global CCategory_GetHighlightedItem stand-in. At 005a04f7 +0x235d CBankFile_Retail::EntryExists becomes [CBankFile::EntryExists](respell/009cc190/PDB_NAMES.tsv). The three companions each passed 8,192 standalone cases per order.

[The supporting changes](compatibility/trade-native-console-production/SUPPORT_NAME_CHANGES.tsv) include the private CacheDef and MostRecentThingDef and MostRecentInventoryItemDef caches, IsWeapon instead of the augmentation stand-in, and CCharString::NullChar instead of a literal variable. At 0099efe0 +0x30 and its inline constructor +0x9, CBasicStringChar is replaced by CBasicString<char> for the native 009a0590 constructor. [Two donors](compatibility/trade-native-console-production/SUPPORT_PDB_NAMES.tsv) contain the new spelling. Neither the old nor the new anonymous namespace hash for SPEC_SUBTITLE is a donor name. The unchanged object is identified by [the Spec_Subtitle registration chain](compatibility/console-map-bounds/updated/special-list/ORIGINAL_WRAPPERS.tsv) at 0121a935, object 013b8b60 and shutdown 01228f25. The old NewActionParamString helper is absent from the corrected 0054dae0 owner. [Staged source checks](compatibility/trade-native-console-production/STAGED_CHECKS.tsv) cover 29 changed support units.

The linked cases use the hero's three inventories, sellable flags and quantities, stock prices below, at and above the wanted threshold, display state, component lookup via hash or symbol map, packed and ordinary text entries, title, barber and tattoo lists, all 39 subtitle dispatches on the ordinary menu, and the action parameter sequences for buying, selling and wanted entries. The three real builders supply the action list insert and node allocation copies. A separate 0042b646 object in an earlier trial introduced incompatible copies. In the final link the 26-byte push_back resolves to 0059fee3 and 0059cb90 respectively and both nested copies are exact. The fixture uses the production five-byte placement new. The earlier fixture's eight-byte copy is excluded. The original standalone test retains a null special-menu case.

## Recursive dependency verification

Conditional on local dependencies. Both orders pass 8,192 inventories, 361 production bodies, 2,049 fields and 71 mapped slots. Production supplies all 67 retained original names. Additional fixtures supply 50 services, including 17 virtual slots. The [extended receipt](compatibility/transitive63/public/VERIFICATION.json) supersedes the earlier nested dependency results. The original direct reports and first hold are preserved above. The forward link retains 4 driver-referenced copies outside the native call walk. See [the supporting checks](compatibility/transitive63/public/DRIVER_REFERENCES.tsv).
