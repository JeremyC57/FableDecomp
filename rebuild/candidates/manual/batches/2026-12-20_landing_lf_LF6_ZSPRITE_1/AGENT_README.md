# LF6_ZSPRITE_1: CEnginePrimitiveManagerRepeatedZSprites::CreatePrimitive calls UpdateRepeatedZSprite under its PDB spelling on the shared header

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ZSPRITE_1.tsv`, `logs/edits.patch`). Built at 7b02606c6e. Gated at 7b02606c6e: `KIT_LF6_ZSPRITE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00BAA780 `?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z` (was `?`).

**Headers.** None changed. The row defines LF3_RENDER_2's guarded opt-in FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_UPDATEREPEATEDZSPRITE (engine/CEnginePrimitiveManagerRepeatedZSprites.h, declaration only) and calls the inherited member.

**Lead** (coordinator, from LF5 / LF3_RENDER_2): 0x00BAA780 now defines its PDB name, but its second spelling ?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSpritesMethods@@QAEXABUCEnginePrimitiveHandleNative@@ABUCRepeatedSpriteDescription@@@Z was still bound by the native view in 0x00BABA70.
**Edit.** The Methods view drops its own UpdateRepeatedZSprite declaration; CreatePrimitive calls the header member through reference casts of its native handle / description views (the same addresses). OBJEQ_RENAME PASS (1 map line, 20 sections, 38 symbols): the object is unchanged but for that relocation name; RELOCATION_MATCH.
**Self.** 0x00BABA70 keeps its made-up Methods-view self spelling (out of this lead's scope; a later self respell needs the native handle / description types ported).
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 2, NOADDR 14); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 3 / 2: the second spelling of 0x00BAA780 leaves; 0x00BABA70 now binds the PDB spelling the row 0x00BAA780 defines.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00baa780 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CEnginePrimitiveManagerRepeatedZSprites::CreatePrimitive calls UpdateRepeatedZSprite under its PDB spelling on the shared header, 1 rows, 1 tracker moves (LF6 kit LF6_ZSPRITE_1)`
- Body: `Link-first: after LF3_RENDER_2 gave 0x00BAA780 its PDB name, CreatePrimitive 0x00BABA70 still called it under a made-up Methods-view spelling. It now calls the shared header's declaration; the object differs only in that relocation name. Built at 7b02606c6e: 1 moves expected (split_fixable -> agree_pdb).`
