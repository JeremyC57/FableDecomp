# CX1_REDEF_1: NUISystem::CRedefinerList::FindRedefinerForAlias defines its PDB name as a pick-any home, and GenerateListItems' copy of it becomes inline

CX1 link-first hand kit (group 1, collisions; rule 3 approved shape (owner 2026-12-19 night: the inline + address-of scaffolding pick-any home)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_REDEF_1.tsv`, `logs/edits.patch`). Built at 7f791e6b15. Gated at 7f791e6b15: `KIT_CX1_REDEF_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00556930 `?FindRedefinerForAlias@CRedefinerList@NUISystem@@IBEPAVCKeyRedefiner@2@W4EGameAction@@AAV?$list@PAVCKeyRedefiner@NUISystem@@V?$allocator@PAVCKeyRedefiner@NUISystem@@@std@@@std@@W4EGameActionSubType@32@@Z` (was `?FindScriptThingByUid_00556930@@YGPAUCThing_00556930@@JPAUCThingList_00556930@@J@Z`).

**Headers.** No header change. The home uses the shared engine/NUISystem_CRedefinerList.h declaration (opt-in FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29, existing) and engine/NUISystem_CKeyRedefiner.h (GetAction / GetSubType, retail Actions +0x19C, SubType +0x1A0) in place of the stand-in's local identity / node / thing views.

**Rule 3 home change (approved shape: inline + address-of scaffolding pick-any home, r16 / ET_1 form).** 0x00556930 NUISystem::CRedefinerList::FindRedefinerForAlias: strong definition on local views -> `inline` member on the shared headers, emitted through an anonymous-namespace scaffolding helper (the member is protected, so the address is taken inside a never-instantiated derived helper class). Copy retired as a strong definer: GenerateListItems 0x00556A40, whose own strong definition of the same spelling becomes `inline` (owner rule 2 of 2026-12-18: allowed once the home is not strong); its copy reads comdat_cmp IDENTICAL to the home (selection 2, bytes, relocation names; gate 6b).
**Why not a declaration edit.** Codex D2 measured it: with only a declaration, 0x00556A40's leaf grows from 1457 to 1517 bytes (retail expands the member at its AddAlias sites and calls 0x00556930 once), so the body must stay visible in that row. Retail compiled both in one TU; the lane's one-row TUs make the home pick-any.
**Owner 0x00556A40 (OWNERS_ADD).** Only the `inline` keyword (and a comment) changes; its leaf stays byte- and relocation-identical (7d LEAFEQ).
**Tests.** 0x00556930 keeps its HEAD behaviour test (a standalone model; it does not link the row).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00556930 (`_global::FindScriptThingByUid_00556930` -> `NUISystem::CRedefinerList::FindRedefinerForAlias`).

**Link items cleared (1).** 0x00556930: the row defines the PDB spelling its caller 0x00556A40 binds (was the stand-in FindScriptThingByUid_00556930, while 0x00556A40 defined the PDB spelling strongly itself), so the address has one spelling and one strong-free definer set.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00556930 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NUISystem::CRedefinerList::FindRedefinerForAlias defines its PDB name as a pick-any home, and GenerateListItems' copy of it becomes inline, 1 rows, 1 tracker moves (CX1 kit CX1_REDEF_1)`
- Body: `NUISystem::CRedefinerList::FindRedefinerForAlias (0x00556930) now defines its Ego_r / FableWin name on the shared CRedefinerList and CKeyRedefiner headers as a pick-any home (rule 3 approved shape: inline member plus address-of scaffolding), and GenerateListItems (0x00556A40), which retail compiled in the same TU and which expands the member at its AddAlias sites, defines its copy inline instead of a second strong definition; the copy is comdat_cmp IDENTICAL and its leaf unchanged. Built at 7f791e6b15: 1 moves expected (split_fixable -> agree_pdb).`
