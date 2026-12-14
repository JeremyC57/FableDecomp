# 005ac10e CTCInventoryTrade::ConstructActualBuyInventoryPC

## PC menu with production item rows and definition loaders

The first hold was a missing test. The optimized 3,532-byte primary passes the original 8,192-case fixture and both combined link orders. Verification is conditional on the [70 local owner updates](compatibility/VERIFIED_OWNER_LINKS.json). Each image has 272 complete matching [bodies](compatibility/trade-native-pc-definitions/NATIVE_BODIES.tsv) and 1,255 [fields](compatibility/trade-native-pc-definitions/NATIVE_FIELDS.tsv). All [210 primary references](compatibility/trade-native-pc-definitions/DIRECT_FIELDS.tsv) resolve to 172 verified production functions, 32 checked string literals, three subtitle statics from this unit, two references to the test's main-game singleton data and one CRT free call. No primary field calls a test-owned function. The frozen checker still reports one warning at 004dd1c4. The 23-byte tree destructor has two verified fields in either order and comes from 004dd1c4.obj or 005ac10e.obj respectively.

The [50 original selectable names](compatibility/trade-native-pc-definitions/ORIGINAL_FIXTURE_OWNERS.tsv) are absent from the grouped test objects. Production supplies 48 of them in both orders. The two unused lifecycle methods at 004df86c and 004df885 have no retained references. The [30 original name mismatches](compatibility/trade-native-pc-definitions/STAGED_NAMES.tsv) include seven primary fields. All 22 relevant references have named production suppliers, including the definition lookups at 009ad9e0 and 009ada10. The eight unrelated candidate mappings concern compiler-generated static wrappers. Their [literal and object associations](compatibility/original-option-static-wrappers/ORIGINAL_WRAPPERS.tsv) rule them out. Five fields still need updates outside the PC-specific family. Those updates are included in the listed local owners.

The [link inputs](compatibility/trade-native-pc-definitions/INPUTS.tsv) include the real subtitle creation, finalization and recursive refresh methods, AddBuyItemToListPC at 005a6ca1 and the CAction ownership and AddParam methods. The expanded test checks seven UI actions, parameter types and values, registered components, item counts, availability and displayed text. UI header scopes for 0059d65a, 0059e6bd and 0059fafe retain the frame settings for their methods. Both 56-byte member-template _M_find copies at 005b1a43 and 005b1a8d now agree across the menu and UI owners. Shared list declarations avoid duplicate push and range helper implementations at 0041db64, 0041db74 and 0042b4c3. The 0042aa29 action-pointer instantiation sees the complete CAction destructor declaration. The constructor at 0054dae0 uses local instantiation scaffolding, removing the prior [strong helper](compatibility/trade-native-pc-definitions/SUPPORT_REMOVED_STRONG.tsv).

The [new owner names](compatibility/trade-native-pc-definitions/FAMILY_NAME_CHANGES.tsv) and [PDB searches](compatibility/trade-native-pc-definitions/FAMILY_PDB_NAMES.tsv) cover the map, list and text additions. The former BinarySearchTree_FindByIntKey at 005b1dd9 and the old map wrapper in 005b30bb at +0xe now use the actual STLport _Rb_tree::_M_lower_bound specialization. This name is inferred from the shared header, exact 37-byte implementation and the linked caller. None of the three spellings was found in the PDBs. The 47-byte component-list copy at 0042bf06 retains its three-donor spelling. Explicitly instantiating the shared list with its range declaration removes the separate strong list-base constructor. Its two fields select the correct constructor and insert method. Both independent tests pass 8,192 cases per order. [Other support names](compatibility/trade-native-pc-definitions/SUPPORT_NAME_CHANGES.tsv) have their own [donor evidence](compatibility/trade-native-pc-definitions/SUPPORT_PDB_NAMES.tsv).

Both menus now call the production UI manager singleton and its lookup by component name. The fixture supplies the component factory by index. Tests exercise a sorted CRC hit and a real symbol-map fallback, and check the resulting name. The manager's constructor and cold virtual services are separate from the tested menu. The production text lookup at 009c95e0 uses packed and ordinary entry data, missing entries and non-text symbols. The empty-character field at +0x1a names CCharString::NullChar at 0129aaf4 in place of the literal stand-in. The original GetTextBySymbol linker spelling remains unchanged. Shared typed methods replace the local entry-reference model. The four additional inline methods at 009c7be0, 009c7d00, 009c8630 and 009c9070 match. The standalone text test passes 8,192 cases in either link order. It supplies async queue callbacks and guards cold file loads. The test does not exercise asynchronous file I/O.

The [catalogued test names](compatibility/trade-native-pc-definitions/TEST_SOURCES.json) include eight from the main test and 29 from the auxiliary tests. These 37 names are transitive services and include cold slots. The separate [list of decoded test references](compatibility/trade-native-pc-definitions/TEST_FIELD_SUPPLIERS.tsv) covers data and 26 distinct test functions per order across the checked bodies. These counts overlap. Cached definition hits exercise real LoadDef, while cold resource loading remains guarded. LNK4078 persists for .rdata attributes. This evidence covers the primary under the specified local updates and does not establish a full game link. Earlier held snapshots below are historical.

<!-- END MENU LINK REVIEW -->

The packet records no_test as the first hold. Write a self-contained behaviour test (C++03, /Od /W3, no /EHsc, include/ only) that links the row object, with a case for every condition in the row and fixtures for its callees.

| Check | Evidence |
| --- | --- |
| source bytes | 3532 |
| native extent | 3532 |
| nonrelocation differences | 0 |
| coff fields | 210 |
| stock counted fields | 178 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | PRIOR_TU_RECEIPT=3,STRING=32,TREE=175 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 005ac10e_TEST PASS 8192 PC trade inventories |
| fixture existing names | 50 |
| fixture registry only | 18 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 7 |
| all matching body split fields | 30 |
| family adjusted split fields | 5 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 1 |
| related units | 31 |
| preexisting matched copy split fields | 0 |
| full verification | VERIFIED WITH 70 LOCAL OWNER UPDATES |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/005ac10e/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

## Recursive dependency verification

Conditional on local dependencies. Both orders pass 8,192 inventories, 328 production bodies, 1,351 fields and 71 mapped slots. Production supplies all 48 retained original names. Additional fixtures supply 42 services, including 17 virtual slots. The [extended receipt](compatibility/transitive63/public/VERIFICATION.json) supersedes the earlier nested dependency results. The original direct reports and first hold are preserved above. The forward link retains 3 driver-referenced copies outside the native call walk. See [the supporting checks](compatibility/transitive63/public/DRIVER_REFERENCES.tsv).
