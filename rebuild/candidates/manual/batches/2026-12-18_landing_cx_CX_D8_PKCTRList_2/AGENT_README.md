# CX_D8_PKCTRList_2

Base: d120534d9764b07adeed875296f7c6ebdc8af543

## Scope

The kit names 30 forwarders in the PLAN6 T2 unit `group:PKCTRList<>`. The assignment covers 15 rows from D8 and 15 from D9. The six item types come from the landed list owners. All 30 method names are descriptive because the sources identify the specializations without giving a PDB or RTTI name for the methods.

Header claims: none. Unlisted rows: none. The 30 changes preserve the original source paths. No test or header contains an old type token. The self symbols have no relocation witnesses, so TABLE_CHANGES.tsv carries only its header.

## Template arguments

The retail image matched SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`. All 30 entries at slots 11 through 15 agree in the abstract and concrete tables. The owner links below distinguish the concrete tables from other lists sharing these forwarders.

- `CBankProcessor.h` gives the first three field types. The constructor at 00c2eed0 binds `CRecordList<SSampleHeader>`, `CRecordList<SDriverRecord>` and `CRecordList<CEventRecord>` in that order. Calls at 00c2eeed, 00c2eefd and 00c2ef0a lead to the table stores at 00c3051d, 00c3060d and 00c306fd.
- The region map calls 00c46ce0 at 00c467fc. The store at 00c46d10 selects 012b7df8. The destructor at 00c46860 models the +4 member as `PKCTRList<SRegionNode>` and binds that exact vftable. This preserves the existing type spelling for this table. The separate entry constructor at 00c46570 is outside the kit.
- `CAmbientSource::Update` and `Finish` identify the two list fields. The stores at 00c47381 and 00c473a8 install their concrete tables. The virtual forwarders follow the slot declarations in `libpk/PKCTRList.h`.

## Evidence

| Address | Name | Basis | Evidence |
| --- | --- | --- | --- |
| 00c2f540 | `PKCTRList<SSampleHeader>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b4998 and 012b4b48` | CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. Both tables point to 00c2f540 in slot 11. |
| 00c2f550 | `PKCTRList<SSampleHeader>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b4998 and 012b4b48` | CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. Both tables point to 00c2f550 in slot 12. |
| 00c2f560 | `PKCTRList<SSampleHeader>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b4998 and 012b4b48` | CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. Both tables point to 00c2f560 in slot 13. |
| 00c2f570 | `PKCTRList<SSampleHeader>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b4998 and 012b4b48` | CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. Both tables point to 00c2f570 in slot 14. |
| 00c2f580 | `PKCTRList<SSampleHeader>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b4998 and 012b4b48` | CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. Both tables point to 00c2f580 in slot 15. |
| 00c2f650 | `PKCTRList<SDriverRecord>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b49d8 and 012b4b90` | CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. Both tables point to 00c2f650 in slot 11. |
| 00c2f660 | `PKCTRList<SDriverRecord>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b49d8 and 012b4b90` | CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. Both tables point to 00c2f660 in slot 12. |
| 00c2f670 | `PKCTRList<SDriverRecord>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b49d8 and 012b4b90` | CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. Both tables point to 00c2f670 in slot 13. |
| 00c2f680 | `PKCTRList<SDriverRecord>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b49d8 and 012b4b90` | CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. Both tables point to 00c2f680 in slot 14. |
| 00c2f690 | `PKCTRList<SDriverRecord>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b49d8 and 012b4b90` | CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. Both tables point to 00c2f690 in slot 15. |
| 00c2f760 | `PKCTRList<CEventRecord>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b4a18 and 012b4bd8` | CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. Both tables point to 00c2f760 in slot 11. |
| 00c2f770 | `PKCTRList<CEventRecord>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b4a18 and 012b4bd8` | CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. Both tables point to 00c2f770 in slot 12. |
| 00c2f780 | `PKCTRList<CEventRecord>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b4a18 and 012b4bd8` | CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. Both tables point to 00c2f780 in slot 13. |
| 00c2f790 | `PKCTRList<CEventRecord>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b4a18 and 012b4bd8` | CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. Both tables point to 00c2f790 in slot 14. |
| 00c2f7a0 | `PKCTRList<CEventRecord>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b4a18 and 012b4bd8` | CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. Both tables point to 00c2f7a0 in slot 15. |
| 00c46a70 | `PKCTRList<SRegionNode>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b7d68 and 012b7df8` | CRegionMap at 00c467d0 owns a list at +4. Destructor 00c46860 installs 012b7df8. Its source and reloc_bindings.tsv both name PKCTRList<SRegionNode> at that table. 00c465f0 inserts 16-byte nodes with the key at +4. Both tables point to 00c46a70 in slot 11. |
| 00c46a80 | `PKCTRList<SRegionNode>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b7d68 and 012b7df8` | CRegionMap at 00c467d0 owns a list at +4. Destructor 00c46860 installs 012b7df8. Its source and reloc_bindings.tsv both name PKCTRList<SRegionNode> at that table. 00c465f0 inserts 16-byte nodes with the key at +4. Both tables point to 00c46a80 in slot 12. |
| 00c46a90 | `PKCTRList<SRegionNode>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b7d68 and 012b7df8` | CRegionMap at 00c467d0 owns a list at +4. Destructor 00c46860 installs 012b7df8. Its source and reloc_bindings.tsv both name PKCTRList<SRegionNode> at that table. 00c465f0 inserts 16-byte nodes with the key at +4. Both tables point to 00c46a90 in slot 13. |
| 00c46aa0 | `PKCTRList<SRegionNode>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b7d68 and 012b7df8` | CRegionMap at 00c467d0 owns a list at +4. Destructor 00c46860 installs 012b7df8. Its source and reloc_bindings.tsv both name PKCTRList<SRegionNode> at that table. 00c465f0 inserts 16-byte nodes with the key at +4. Both tables point to 00c46aa0 in slot 14. |
| 00c46ab0 | `PKCTRList<SRegionNode>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b7d68 and 012b7df8` | CRegionMap at 00c467d0 owns a list at +4. Destructor 00c46860 installs 012b7df8. Its source and reloc_bindings.tsv both name PKCTRList<SRegionNode> at that table. 00c465f0 inserts 16-byte nodes with the key at +4. Both tables point to 00c46ab0 in slot 15. |
| 00c476a0 | `PKCTRList<CAmbientTrigger>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b7e68 and 012b7f88` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the pending trigger list at +8. Constructor 00c47340 installs 012b7f88 at this offset. Trigger construction is at 00c62320. Both tables point to 00c476a0 in slot 11. |
| 00c476b0 | `PKCTRList<CAmbientTrigger>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b7e68 and 012b7f88` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the pending trigger list at +8. Constructor 00c47340 installs 012b7f88 at this offset. Trigger construction is at 00c62320. Both tables point to 00c476b0 in slot 12. |
| 00c476c0 | `PKCTRList<CAmbientTrigger>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b7e68 and 012b7f88` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the pending trigger list at +8. Constructor 00c47340 installs 012b7f88 at this offset. Trigger construction is at 00c62320. Both tables point to 00c476c0 in slot 13. |
| 00c476d0 | `PKCTRList<CAmbientTrigger>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b7e68 and 012b7f88` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the pending trigger list at +8. Constructor 00c47340 installs 012b7f88 at this offset. Trigger construction is at 00c62320. Both tables point to 00c476d0 in slot 14. |
| 00c476e0 | `PKCTRList<CAmbientTrigger>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b7e68 and 012b7f88` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the pending trigger list at +8. Constructor 00c47340 installs 012b7f88 at this offset. Trigger construction is at 00c62320. Both tables point to 00c476e0 in slot 15. |
| 00c477b0 | `PKCTRList<CAmbientChannel>::GetFirst` | `one-source:libpk/PKCTRList.h slot 11 at 012b7ea8 and 012b7fd0` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the channel list at +0x38. Constructor 00c47340 installs 012b7fd0 at this offset. Channel construction is at 00c62120. Both tables point to 00c477b0 in slot 11. |
| 00c477c0 | `PKCTRList<CAmbientChannel>::GetLast` | `one-source:libpk/PKCTRList.h slot 12 at 012b7ea8 and 012b7fd0` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the channel list at +0x38. Constructor 00c47340 installs 012b7fd0 at this offset. Channel construction is at 00c62120. Both tables point to 00c477c0 in slot 12. |
| 00c477d0 | `PKCTRList<CAmbientChannel>::GetItemByIndex` | `one-source:libpk/PKCTRList.h slot 13 at 012b7ea8 and 012b7fd0` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the channel list at +0x38. Constructor 00c47340 installs 012b7fd0 at this offset. Channel construction is at 00c62120. Both tables point to 00c477d0 in slot 13. |
| 00c477e0 | `PKCTRList<CAmbientChannel>::Reserve` | `one-source:libpk/PKCTRList.h slot 14 at 012b7ea8 and 012b7fd0` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the channel list at +0x38. Constructor 00c47340 installs 012b7fd0 at this offset. Channel construction is at 00c62120. Both tables point to 00c477e0 in slot 14. |
| 00c477f0 | `PKCTRList<CAmbientChannel>::GetCount` | `one-source:libpk/PKCTRList.h slot 15 at 012b7ea8 and 012b7fd0` | CAmbientSource::Update 00c47300 and Finish 00c472b0 type the channel list at +0x38. Constructor 00c47340 installs 012b7fd0 at this offset. Channel construction is at 00c62120. Both tables point to 00c477f0 in slot 15. |

## Before the gate

The pending validator accepted all 30 decisions against the 50 ledger lines in the complete checkout. The source and test search found the six old item tokens only in the 30 reserved sources. The dry run and actual run each identified 108 replacements. The placeholder gate reported zero new placeholders.

`respell_batch.py` proved all 30 whole objects under the rename map with no fallback leaf comparisons or new NEQ copies. The two objects for each row each define a single pick-any external (COMDAT selection 2). None defines a vftable. The new-symbol census found zero other definitions or references in 468 candidate objects. Strict recheck with includers gave 30 MATCH and 30 test passes with no additional includers. SELF_SYMBOLS.tsv records these grades. No row was left out.

The batch tool initially predicted zero moves before descriptive names were attached. Its provisional tracker counted the 30 names as unverified. The kit replaces the provisional tracker file with the output of `mv.py` after applying the self and descriptive tables. The generic self-witness additions from the batch tool were excluded because the owner objects do not reference these symbols. The existing 43 multi-target relocation symbols are unchanged.

## Landing checks

The stock `land_check.sh` completed in 611 seconds on the base above. The final line in [logs/gate.log](logs/gate.log) is `KIT_CX_D8_PKCTRLIST_2_GATES_PASS`.

| Check | Result |
| --- | --- |
| Scope and ownership | 30 existing owner rows in `rows.txt` and `OWNERS.tsv`, 30 source replacements, no new rows. The pipeline5 reservation check returned `RESERVED_OK`. |
| Strict regrade | All 30 rows graded MATCH and all 30 behavior tests passed with strict leaf and header checks. |
| Rename equality | All 30 whole objects passed `OBJEQ_RENAME`. No leaf exceptions were needed. |
| Pick-any copies | `pk_all` gained zero EQ, NOADDR or NEQ copies. No copies without a home were added. |
| Tracker and bindings | All 30 moves went from `standin` to `agree_descriptive`. No other address gained a spelling. No residual binders, orphan symbols or widened self bindings. No relocation edits or new multi-target bindings. |
| Vftables | No owner object defined a vftable. No exceptions were needed. |
| Headers | No header edits or additional includers. No new header warnings or placeholder identifiers. |
| Strong definitions and link | The census read 14,598 candidate objects and found no outside definition of any new self. No strong-definition clashes. Both owner links succeeded with no duplicate definitions. |

LEFT: none. `LEFT.tsv` contains only the header. No ports were queued.

## Landing

Queue subject: `land: Name 30 PKCTRList forwarders for six libpk item types (Codex kit CX_D8_PKCTRList_2)`

Body: Use the bank, region map and ambient source owners to identify six list specializations. Each abstract and concrete table pair agrees on the five forwarders in slots 11 through 15. Record the methods as descriptive names. All 30 objects match under the rename map and all 30 behavior tests pass.
