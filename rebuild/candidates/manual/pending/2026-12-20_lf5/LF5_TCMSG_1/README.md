# LF5_TCMSG_1: Five NTCMessages message GetType overrides define their PDB names instead of the shared T::Get stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_TCMSG_1.tsv`, `logs/edits.patch`). Built at 8f3ef180dc. Gated at 8f3ef180dc: `KIT_LF5_TCMSG_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x004CB770 `?GetType@CMessageClearPrimitives@NTCMessages@@UBEKXZ` (was `?Get@T@@QAEHXZ`), 0x005D8CB0 `?GetType@CMessageOnPickup@NTCMessages@@UBEKXZ` (was `?Get@T@@QAEHXZ`), 0x0071B820 `?GetType@CMessageOnMorphChanged@NTCMessages@@UBEKXZ` (was `?Get@T@@QAEHXZ`), 0x007A6670 `?GetType@CMessageOnMeshReplaced@NTCMessages@@UBEKXZ` (was `?Get@T@@QAEHXZ`), 0x007E8330 `?GetType@CMessageOnSetThingOwner@NTCMessages@@UBEKXZ` (was `?Get@T@@QAEHXZ`).

**Headers.** None changed (no shared header models these message classes; local declarations with the PDB signature, as the landed NTCMessages::CMessageBase::GetType 0x004C6FD0). Declaration edits in the local views of 0x007E8310 / 0x007E8590 (GetType no longer inline).

**Rows.** NTCMessages::CMessageClearPrimitives 0x004CB770 (type 1), CMessageOnPickup 0x005D8CB0 (2), CMessageOnMorphChanged 0x0071B820 (3), CMessageOnSetThingOwner 0x007E8330 (4), CMessageOnMeshReplaced 0x007A6670 (5): `mov eax,N ; ret`, all MATCH. Each address is slot 1 of its class's retail RTTI vftable (symbol map `vt`, measured 100 %).
**Inline copies retired by declaration.** The landed 0x007E8310 (CMessageOnSetThingOwner constructor) and 0x007E8590 (CTCOwnedEntity::SetPOwner) declared GetType inline in their local class views, so each emitted a pick-any copy of ?GetType@CMessageOnSetThingOwner@NTCMessages@@UBEKXZ beside the strong row 0x007E8330 (strong-definition clash). Both now only declare it (declaration edit; both stay RELOCATION_MATCH): retail has the one out-of-line copy at 0x007E8330 that both vtables point to. Not a rule 3 home: the row stays an ordinary strong definition.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (5).** all five are group-1 collisions (C_strong, C_shared_spelling_head) on the made-up stand-in `?Get@T@@QAEHXZ` (136 definers at HEAD): each stops defining it and defines its own PDB spelling, the one its vftable slot names.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 004cb770 standin -> agree_pdb; 005d8cb0 standin -> agree_pdb; 0071b820 standin -> agree_pdb; 007a6670 standin -> agree_pdb; 007e8330 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five NTCMessages message GetType overrides define their PDB names instead of the shared T::Get stand-in, 5 rows, 5 tracker moves (LF3 kit LF5_TCMSG_1)`
- Body: `Five NTCMessages message classes' GetType overrides take their PDB names (slot 1 of each retail vftable) and leave the shared T::Get stand-in. Built at 8f3ef180dc: 5 tracker moves expected (EXPECTED_MOVES.tsv).`
