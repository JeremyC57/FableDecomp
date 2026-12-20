# CX1_PKLIST_1: PKCTRList<CListItem> pilot: its destructor, deleting destructor and five list forwarders define their template-member names instead of local stand-ins, and its 18-byte constructor lands, binding the list vftable

CX1 link-first hand kit (libpk PKCTRList pilot (coordinator rulings 2026-12-19: VT_ACCEPT with vtnortti evidence, the ctor 0x00C09DE0 lands in the kit, the 5 forwarders respelt, not rule 3)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PKLIST_1.tsv`, `logs/edits.patch`). Built at 3f7490a3c8. Gated at 3f7490a3c8: `KIT_CX1_PKLIST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (7).** 0x00C098B0 `??1?$PKCTRList@UCListItem@@@@UAE@XZ` (was `??_7T@@6B@`), 0x00C09E00 `??_G?$PKCTRList@UCListItem@@@@UAEPAXI@Z` (was `?VecDel@T@@QAEPAXI@Z`), 0x00C09BC0 `?MorphToArray@?$PKCTRList@UCListItem@@@@UAEXXZ` (was `?Run@T@@QAEXXZ`), 0x00C09BD0 `?MorphToTree@?$PKCTRList@UCListItem@@@@UAEXXZ` (was `?Run@T@@QAEXXZ`), 0x00C09BE0 `?Find@?$PKCTRList@UCListItem@@@@UAEPAUCListItem@@PBU2@@Z` (was `?IsNewDestinationGoingToResetNavigation@CTCCreatureNavigation@@QAE_NPAVC3DVector@@@Z`), 0x00C09C00 `?Remove@?$PKCTRList@UCListItem@@@@UAEXPAUCListItem@@@Z` (was `?IsNewDestinationGoingToResetNavigation@CTCCreatureNavigation@@QAE_NPAVC3DVector@@@Z`), 0x00C09C20 `?Add@?$PKCTRList@UCListItem@@@@UAEXPAUCListItem@@@Z` (was `?Run@T@@QAEXH@Z`).

**Headers.** No header change. Every row is an explicit instantiation of the shared libpk/PKCTRList.h template (`template class` members, as ruled for CCountedPointer: not rule 3).

**Instances.** PKCTRList<CListItem> (vftable 0x012B1BC0). Per instance: the out-of-line destructor, the deleting destructor (slot 4), the five container forwarders (slots 5-9), and the new 18-byte constructor (the only code reference to the vftable).
**New rows (1).** The constructor 0x00C09DE0 (RELOCATION_MATCH, tests `<addr>_TEST PASS`); each binds its vftable (TABLE_CHANGES add, the new constructor as witness) and defines FABLE_RETAIL_PKCTRLIST_DTOR so the ??_G copy it emits is comdat_cmp IDENTICAL to its deleting-destructor row's.
**Destructors.** Each ??1 row's base CTypedListBase vftable store now binds `??_7CTypedListBase@@6B@` (landed 0x012B1AB0) instead of the stand-in `??_7T@@6B@` (HAND line).
**Vftables (VT_ACCEPT, 2 objects).** libpk has no RTTI, so vtgate2 reads `retail vftable not found` (logs/vt_<a>.expected); vtnortti (logs/vtnortti_<a>.txt) reads every slot OK and the ??_G bytes EQ, its only BAD line RETAIL_LONGER: the next dword is the next table's first entry (_purecall, or slot 0 of the list's stack-visitor table, code-referenced by its ForEach; coordinator rulings (1) and INVDRAW_2 note 1); hand checks of all 16 slots: logs/vt_<vftable>_hand.txt.
**Tests.** The forwarder tests are behaviour tests that link the row (a recording container), keeping their catalog patterns; destructor and deleting-destructor tests unchanged.
**Names.** Descriptive (libpk light-name rule; libpk is in no PDB name set, FSE manifest or retail string); descriptive_names lines (DESCRIPTIVE.tsv add). The constructors' parameter type is the header's existing container class PKCContainer_00c17b70 (156 landed files); the placeholder gate's note on it is accepted for that reason (PLACEHOLDER_OK.tsv; coordinator ruling 2026-12-19, logged as naming debt).

**Oracle names (7).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C098B0 (`_global::SetMemberConst_00c098b0` -> `PKCTRList<CListItem>::~PKCTRList`), 0x00C09E00 (`CVtable_012b1bc0::`scalar deleting destructor'` -> `PKCTRList<CListItem>::`scalar deleting destructor'`), 0x00C09BC0 (`sub_00c09bc0` -> `PKCTRList<CListItem>::MorphToArray`), 0x00C09BD0 (`sub_00c09bd0` -> `PKCTRList<CListItem>::MorphToTree`), 0x00C09BE0 (`CTCCreatureNavigation::IsNewDestinationGoingToResetNavigation` -> `PKCTRList<CListItem>::Find`), 0x00C09C00 (`CTCCreatureNavigation::IsNewDestinationGoingToResetNavigation` -> `PKCTRList<CListItem>::Remove`), 0x00C09C20 (`CVtable_012b1b78::vfunc_9` -> `PKCTRList<CListItem>::Add`).

**Link items cleared (2).** the CX1 list items 0x00C098B0, 0x00C09E00: each destructor (split_unknown) and deleting destructor (standin) row now defines the template-member spelling its vftable slot names (each vftable bound by its new constructor row). The other 5 respelt rows (the list forwarders, not CX1 list items) also stop defining the shared gap-scan stand-ins (such as ?Run@T@@QAEXXZ).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (9).** 00c09e00 standin -> agree_descriptive; 00c09de0 - -> standin; 012b1bc0 - -> agree_unverified; 00c098b0 split_unknown -> agree_descriptive; 00c09bc0 standin -> agree_descriptive; 00c09bd0 standin -> agree_descriptive; 00c09be0 standin -> agree_descriptive; 00c09c00 standin -> agree_descriptive; 00c09c20 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: PKCTRList<CListItem> pilot: its destructor, deleting destructor and five list forwarders define their template-member names instead of local stand-ins, and its 18-byte constructor lands, binding the list vftable, 8 rows, 9 tracker moves (CX1 kit CX1_PKLIST_1)`
- Body: `PKCTRList instance CListItem now defines its destructors, deleting destructors and container forwarders as explicit instantiations of the shared libpk/PKCTRList.h template, and the constructor lands as new 18-byte rows binding each list vftable. Built at 3f7490a3c8: 9 moves expected (- -> agree_unverified, - -> standin, split_unknown -> agree_descriptive, standin -> agree_descriptive).`
