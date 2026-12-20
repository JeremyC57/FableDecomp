# LF10_RHSCOPY_1: CRightHandedSet's copy constructor becomes a pick-any home at 0x0049CF80 on the shared header, so the twelve identical copies other rows emit no longer clash with a strong definition

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF10_RHSCOPY_1.tsv`, `logs/edits.patch`). Built at a7c617e4e3. Gated at a7c617e4e3: `KIT_LF10_RHSCOPY_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0049CF80 `??0CRightHandedSet@@QAE@ABV0@@Z` (was `??0CRightHandedSet@@QAE@ABV0@@Z`).

**Headers.** One guarded, default-off opt-in: engine/CRightHandedSet.h FABLE_RETAIL_CRIGHTHANDEDSET_CALLED_COPY (the copy constructor declared, joining the existing SHOT_PASS30 / PARTICLE_PASS32 declaration condition; only this kit's 0x007BD2D1 sets it; 4b kit rows only). The home row takes the shared header with its existing opt-ins FABLE_RETAIL_CRIGHTHANDEDSET, FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26 (the inline copy constructor, Up then Forward) and FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE (GetRight declared only, 0x0049CE00), in place of its local class model.

**Homes:** 0x0049CF80 CRightHandedSet::CRightHandedSet(const CRightHandedSet&) (`??0CRightHandedSet@@QAE@ABV0@@Z`), rule 3 construction-scaffold form: the shared header's inline body plus a file-local helper that copy-constructs once (`new CRightHandedSet(other)`), so the unit emits the copy constructor as a selection-2 COMDAT. There is no address-of (a constructor's address cannot be taken) and no inline_depth pragma: VC7.1 does not inline the call. Copies retired: none (the 12 identical copies stay; 0x007BD2D1's differing copy becomes a declaration, below). The 12 copies other rows emit stay as they are, each comdat_cmp IDENTICAL to the new home: 0x007BD527, 0x00787AE0 (header opt-in FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26), 0x00835FD0, 0x00870B30, 0x007F18B0, 0x007FD430, 0x00779000, 0x0077BD70, 0x00778E70, 0x0049D380, 0x00550A70, 0x007E8870 (row-local inline copy constructors). Before this kit they were pick-any copies against a strong definition, an LNK2005.
**R4b caller edit (1).** 0x007BD2D1 (NThingShot::CTCShotDefinitionThrow::OnSubShotTrigger) emitted a differing pick-any copy of ??0CRightHandedSet@@QAE@ABV0@@Z: 46 bytes against the home's 43, because the compiler-generated copy took the unit's frame pointer (optimize("y", off)). Retail calls the home (0x007BD3EC -> 0x0049CF80). The row sets FABLE_RETAIL_CRIGHTHANDEDSET_CALLED_COPY before its header include, so the header declares the constructor and the object drops exactly that COMDAT. The leaf is unchanged (R4b conditions 1-5; R4B.tsv; private respell_batch --r4b, LF6's copy).
**Retail evidence for an inline copy constructor.** vector<CTCShop::GoodsPlace>::push_back 0x00778210 copies the members in place (0x0077821C..0x00778252), while 20 call sites reach 0x0049CF80 out of line (0x005D8F0A..0x005D8FBA x12, 0x007BD3EC / 0x007BD59E / 0x007BD626 / 0x007BD6C9, 0x00832A57, 0x008715CF / 0x0087168D, 0x00871C3A) and there are no data references. So the body is the pick-any COMDAT the linker kept, and its callers must still bind a callable home.
**Proof.** The leaf grades MATCH (43 bytes); four other rows (0x006E11F0, 0x006DFFB0, 0x007DCCB0, 0x007DE030) inline the constructor and emit no copy.
**Review.** This is LF10's first rule 3 kit of the construction-scaffold (no-helper) form, sent to the coordinator before queueing.
**Ownership.** link_first ownership; LF10 (successor of LF9 / LF8 / LF7 / LF5).

**Link items cleared (1).** group 1: the strong ??0CRightHandedSet@@QAE@ABV0@@Z at 0x0049CF80 against 12 identical pick-any copies (an LNK2005 in a full link) becomes one pick-any home with identical copies.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CRightHandedSet's copy constructor becomes a pick-any home at 0x0049CF80 on the shared header, so the twelve identical copies other rows emit no longer clash with a strong definition, 1 rows, 0 tracker moves (LF3 kit LF10_RHSCOPY_1)`
- Body: `CRightHandedSet's copy constructor at 0x0049CF80 becomes a pick-any home built from the shared header's inline body, so the twelve identical copies that other rows emit link against it instead of clashing with a strong definition. Built at a7c617e4e3: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
