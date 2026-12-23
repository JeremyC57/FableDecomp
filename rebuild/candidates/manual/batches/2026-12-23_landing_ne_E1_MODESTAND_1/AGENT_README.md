# E1_MODESTAND_1: ~CModeStandBase gets its virtual spelling, three power-up modes use the shared mode classes

Built at 0abbb9031a with `respell_batch.py prep / build --headers --model` (edits: `logs/edits.patch`). 4 rows. No function byte changes, no shared header changes.

**Problem.** 0x0073D860 was landed as `??1CModeStandBase@@QAE@XZ`; Ego_r.pdb (0x00525F00) and FableWin.pdb (0x01DD6520) have the virtual spelling `??1CModeStandBase@@UAE@XZ` (found by editor ED2). Three landed constructors, 0x008DB030, 0x008DB0E0 and 0x008DB190 (CModeGuildmasterPowerUpHeal, Shield, Speed), had small copies of the mode classes. Their copy of CModeStandBase declared no destructor, so each object made one under exactly that name (measured in 0x008DB030: 7 bytes, retail has 278). A link that takes such a copy frees none of the six animations.

**Edit.**
- 0x0073D860 uses engine/CModeStandBase.h and engine/CTCCreatureModeManager.h; its own copies of the two classes are gone.
- The three constructors use the same headers, engine/CAnimFilterOfGroup.h and stlport/fable_containers.h. The shared class declares the destructor, so those copies are gone. The modes list their overrides (FableWin.pdb class records; for Heal and Speed as in RS3's text, for Shield from the retail table 0x012685F0).

**Measured on the objects against Fable.exe.**
- Own function equal in all four rows.
- Class tables: GATE2 OK in all four objects.
- Deleting destructor, destructor and their calls are retail's in the three constructors: 0x00743510 / 0x00743530, 0x007435E0 / 0x00743600, 0x007436B0 / 0x007436D0. The destructors are identical pick-any copies of landed rows.
- `??_GCAnimFilterBase` is equal to its home 0x0041CCE4 (29 bytes) in all four.

**Checks.** strict leaf 4 of 4; pre-check passed, no naming move; kit tests 4 of 4 (the landed tests, unchanged); call targets 46 references, 0 bad; class tables 4 objects OK; strong definitions 0 clashes; no landed object outside the kit defines the new name; pk_all 0 gained; orphan check 0; ship dry rc 0.

**Bookings (NOHOME_BOOK.tsv, 3 names).** The deleting destructors of the three modes are reached through the class table and their rows are landed under private names: each is booked at slot 0 of its table and graded there.

## Landing
- Queue subject: `land: ~CModeStandBase gets its virtual name, three power-up modes stop making their own (E1_MODESTAND_1)`
- Body: `Name-risk work, lists RS3, RS4 and RS6. No function byte changes.`
