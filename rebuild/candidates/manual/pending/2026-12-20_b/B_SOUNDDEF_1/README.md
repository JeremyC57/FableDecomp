# B_SOUNDDEF_1: 13 rows, GetSubDef<CEntitySoundDef> has one body, and tc_sound_player.obj becomes one unit

Account B link-first kit (B6; the unit's sources by B5), strong copies. Built at 63c711835c. Gated at 3e3f5ba7ae. Needs B_STRONG_HDR_1 (landed). No header edit.

**Problem.** Home 0x0065F604 CDefClassBase::GetSubDef<CEntitySoundDef> is strong. Callers reach it under other spellings, and five hold their own copy, four of them with other bytes. CTCSoundPlayer's three criteria
functions are one retail compiland, but 0x0066BD00 carried a stand-in of 0x0066BC10.

**Fix.**

| Row | Change |
|---|---|
| 0x0065F604 | the specialization becomes `inline`, kept by an address in this file: strong becomes pick-any (rule 3), bytes unchanged |
| 0x00665F90 0x0066B040 0x006E0BE0 0x007C04A0 | call it by its name through the shared headers |
| 0x00698A30 0x00779EF0 0x008643A0 | their own strong copies (182, 162 and 156 bytes; the home has 162) become the shared body |
| 0x00730A00 0x0077A180 | their differing pick-any copies (51 and 182 bytes) become the shared body; the local models go |
| 0x0066BC10 | owner of the unit; holds the three bodies |
| 0x0066BD00 0x0066BDF0 | Option S thin rows of 0x0066BC10 |

**Other names.** 0x006E0BE0 calls 0x0071A940 as CTCParticleAttachmentTracker::SetParticleAsAttached (both PDBs). 0x007C04A0 calls 0x0066ACE0
and 0x007197C0 by their homes' names. 0x007C04A0 becomes NThingShot::CTCShotDefinitionBase::UpdateCreatureAwarenessOfMe, protected and virtual (both PDBs). 0x0066BDF0 calls 0x0066BC10 as private (AAE), as it is.

**Parents first.** The only strong copies the owner 0x0066BC10 has are the bodies of its two thin rows.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). Eight rows change no name in the graded function (0x0065F604 0x0066BC10 0x0066BD00 0x00698A30
0x00730A00 0x00779EF0 0x0077A180 0x008643A0). The stock builder reverts a row without a rename, so the kit was built with a private copy of respell_batch.py that lets these through the same leaf-equality and pick-any
checks (as in B_STRONG_20). The gate is the shared one, unchanged. Each copy the ported rows hold of a landed home was compared with it (`logs/HOMECMP.txt`).

**0x0077A180.** It walks a map<long, long> with a const_iterator, so its object also shows a copy of the iterator's operator++, which nothing calls (home 0x005B16FF, a size-mode function). The existing opt-in
FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26 does not remove the copy. It is booked in PK_DEBT.tsv: identical to the copy landed 0x006CF530 already shows.

**Differing copies, all at HEAD too and none of them called.** 0x006E0BE0: 0x006E0590. 0x00779EF0: 0x004292C0 and 0x004294E2. 0x0066BC10: CCharString's deleting destructor, against 0x004509F8 and 0x00CD22A4.

**Left.**
- 0x008C1F70 binds the home as GetSubDef<CEntitySoundDef> with another out-pointer type. Its port grades RELOCATION_MATCH only with a visible body of 0x00669D30 CSpecialEffectsDef::GetEffectFromString, which would turn its strong
  copy of that function pick-any while 29 other landed rows hold strong copies (step 6b stops there). It follows once those are gone.
- 0x006594BB (pointer to a non-const def) and 0x0066B1D0 (stand-in GetSubDef_0065f604) still bind the home under other spellings; their table lines stay.
- 0x00698B20, 0x00698C30, 0x00698E40 and 0x00699090 reach 0x00698A30, a function in an anonymous namespace, by other spellings.
- 0x00730A00 keeps its self CTCDoor_Methods::PlaySoundW. The PDB name is CTCDoor::PlaySoundW, protected; ten rows use CTCDoor_Methods, which is a class rename of its own.

**Moves.** EXPECTED_MOVES.tsv (5).

## Landing
- Queue subject: `land: GetSubDef<CEntitySoundDef> has one body for its callers, and three CTCSoundPlayer rows become one unit, 13 rows, 5 tracker moves`
- Body: `Link-first (account B, B6 and B5, kit B_SOUNDDEF_1): 0x0065F604 turns pick-any; nine callers use the shared template instead of stand-ins or their own copies; 0x0066BD00 and 0x0066BDF0 are thin rows of 0x0066BC10. Leaves unchanged, no header edit. Built at 63c711835c.`
