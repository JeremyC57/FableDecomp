# B12B landings, 2026-12-08 (Account B)

Both RELOCATION_MATCH + `<addr>_TEST PASS` on cl 13.10.3077 (strict headers, no header overlay, default flags). Per-row routes: `NOTES_<addr>.md`.

| row | grades | route |
|---|---|---|
| 0x0078FD60 CTCDivineWrath::FrameUpdate | 11 | park50 HELD_EXACT_PRIMARY: the leaf was already exact; the 13 NEQ pick-any copies went to 0 by giving each companion COMDAT its landed owner's header opt-ins (EPIC_SPELL_FRAME / NYMPH_ATTACK / SPELL_CREATURE_INFO_DEFAULT / SPELL_EFFECT_COPY, the GetAllThingsInRoughArea owner set, GETDEF_NAME_ORIGINAL, FABLE_STLP_OUTOFLINE_UNINIT_COPY/_FILL_N). pk_all 52 EQ / 0 NEQ. Test: the park50 standalone fixture (its FrameUpdate body is token-identical to the row's); omission control (line 227 deleted) fails. |
| 0x00795300 CTCUnholyPower::FrameUpdate | 1 | The twin of 0x0078FD60: the same header opt-ins on the CTCUnholyPower body; leaf exact and every copy EQ on the first grade. |

**Name fixes for A** (`NAME_FIXES_<addr>.tsv`, appended to `naming/NAME_FIXES_QUEUE.tsv` as chunk `acctB_b12b`): the vland RELOC_NAME warnings
are landed stand-in or stale spellings of STL / template instances whose copies in these objects are byte-EQ at the address
(0x00668B80, 0x006F09D0, 0x00792240, 0x0078E3F0, 0x00793A00, 0x007926C0, 0x0078E5B0). 0x00792640 map::erase: the landed self equals
ours, only its catalog label (CCreatureGroupCrowd_RemoveAt) is stale. 0x0078E5B0 may be an ICF fold of the CIntelligentPointer copy ctor and
the template ctor (identical bodies; FableWin's FrameUpdate calls only the template ctor).
