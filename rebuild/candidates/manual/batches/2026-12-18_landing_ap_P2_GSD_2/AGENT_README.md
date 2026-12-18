# Kit P2_GSD_2: GetSubDef<CHairCardDef> loses its last stand-in caller and CTCInventoryItem::GetHairCardDef() takes its PDB spelling, under a scoped size-body opt-in for CDefPointer<CDefClassBase>, 1 row, 2 tracker moves

Producer P2 (PLAN6, lane C units), queue unit group:GetSubDef<>() (symbol-map unit 003), under the 2026-12-18 coordinator ruling
"GetSubDef<T> binders that need the template body form" (EXTRA_RULES). Built at f164ee5f52 with `respell_batch.py prep` / `build --headers`.

**0x005D9430 CTCInventoryItem::GetHairCardDef() const.** The row called the same-TU stand-in body
`?GetSubDefHairCard@CDefClassBase@@QAE_NAAUCDefPointer@@@Z` on row-local CDefBase / CDefPointer / CDefClassBase / CThing / CTCInventoryItem
models. It now uses the shared headers in the 0x005D9A10 form (the static twin): engine/CThing.h, CThingBaseDef.h, CHairCardDef.h
(_TYPENAME), CDefinitionManager.h with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY, and CTCInventoryItem.h. The body is
`CDefPointer<const CThingBaseDef> def(ParentThing->GetPBaseDef()); if (!def.IsNull()) { ...; if (def->GetSubDef(&card_def)) return card_def; }`.
The declaration-only form (the P2_GSD_1 0x007EF700 form) changes the leaf: the out slot escapes, so it is reloaded after the call. The
noinline template body lets VC7.1 see that it does not.
- Self respell: `?GetHairCardDef@CTCInventoryItem@@QAE?AUCDefPointer@@XZ` -> `?GetHairCardDef@CTCInventoryItem@@QBE?AV?$CDefPointer@$$CBVCHairCardDef@@@@XZ`
  (Ego_r.pdb 0x0055A390 / FableWin.pdb 0x01E01970). It is declared by the new add-only nested opt-in
  FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_HAIRCARDDEF in engine/CTCInventoryItem.h (declaration only; no layout change; needs _CARDDEFS).
  No landed row binds either spelling (the function is unreferenced in the image).
- Callee: `??$GetSubDef@VCHairCardDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHairCardDef@@@@@Z` 0x005DA180. The row's pick-any copy of it
  is EQ to the home (182 B). LEAFEQ: 128 bytes, 1 relocation, under the one callee pair.
- The behaviour test is unchanged (it is self-contained and does not link the row object).

**The opt-in (engine/CDefPointer.h FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY, add-only, off by default).** The body form
releases the manager's CDefPointer<CDefClassBase> temporary, so a /O2 row emits pick-any copies of
`?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` and `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (27 B each). Their homes 0x00485033 / 0x0048550C
are the 24-byte copies of a size TU. The block specializes both members with the default bodies, token for token, under
`optimize("s", on)` / `optimize("", on)`. This is the NF357 per-type size-body device, and the CHeroCombatDef Release + destructor pair is
already in the same header. With it the row's copies are EQ (pk_all: Release 24 EQ 0x00485033, ~ 24 EQ 0x0048550C; comdat_cmp of the
row's Release against the home's object: IDENTICAL), and the row gains no NEQ copy.
- **Release and destructor under one opt-in** (accepted by the coordinator's 2026-12-18 amendment of the ruling, the CHeroCombatDef pair form). The ruling text named only Release. Measured, the body form also gains the `??1` copy (NEQ at a table
  address, which gate step 5 (gained.py) would HOLD). The earlier premise "the only gained NEQ copy is Release" was incomplete. The one opt-in therefore
  covers both members (the smaller deviation: one scoped block, as the CHeroCombatDef precedent).
- **Header census (9284 includers of the two changed headers, 1 differs).** The one includer whose preprocessed text differs is the kit row
  0x005D9430 itself: it is the only source that defines FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY and
  FABLE_RETAIL_CTCINVENTORYITEM_INSTANCE_HAIRCARDDEF. Both blocks are add-only and off by default, so every other includer preprocesses as at
  HEAD (gate step 4b passes). The row is allowed to differ because it is the kit's own proven row (LEAFEQ above, pk_all no gained NEQ), not
  an includer outside the kit.
- **Clears every body-form binder it touches.** In this kit that is the one row. Scratch evidence for the landed emitters: 0x005D9A10 compiled
  with the macro added (not staged) goes from NEQ to EQ on both copies (leaf grade unchanged). Landed emitters can strike their identical
  27-byte copy debt (P4B_R13A OUTSIDE_COPIES) by adding the macro later.

**Addresses taken.** 005da180 (binder 005d9430), 005d9430 (self) (lane C / P2).

**Moves (2).** 005da180 split_fixable -> agree_pdb; 005d9430 agree_unverified -> agree_pdb.

**Left in the unit (measured, not staged).**
- 0x007EA960 GetSubDef<CTargetingDef> (binders 0x007F59C0, 0x007F98E0, 0x008039A0; the move needs all three). 0x007F59C0 ports
  declaration-only (RELOCATION_MATCH, no pick-any lines, self kept as the QAE spelling 0x008026A0 binds). 0x007F98E0 in the body form with this
  opt-in is leaf RELOCATION_MATCH, but it gains NEQ copies of CDefPointer<const CTargetingDef> Release / ~ (27 v the size-mode homes
  0x004D6954 / 0x004D9947): a second per-T size body, beyond this ruling. 0x008039A0 is a large local model (interface map, world, carrying).
- 0x007BD2A7 is a size-mode row (row-head `optimize("s", on)`), so the opt-in cannot be used there (GOTCHAS 2026-11-24).
- 0x007EF600, 0x006A2540, 0x006CF480, 0x0096C2E0, 0x007B7140 and the four CTCHeroMorph rows carry 8 to 18 local classes each.
- 0x0042B0A2 (binders disagree on T) and 0x007B8680 stay out, as before.

## Landing
- Queue subject: `land: P2_GSD_2, GetSubDef<CHairCardDef> loses its last stand-in caller and CTCInventoryItem::GetHairCardDef() takes its PDB spelling, with a scoped size-body opt-in for CDefPointer<CDefClassBase> Release and destructor, 1 row, 2 tracker moves (PLAN6 kit P2_GSD_2)`
- Body: `0x005D9430 moves off its row-local def models and same-TU GetSubDef stand-in onto the shared headers in the 0x005D9A10 body form and takes the PDB spelling GetHairCardDef() const. The new add-only engine/CDefPointer.h opt-in FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY makes the row's CDefPointer<CDefClassBase> Release and destructor copies the size-mode homes' bodies (0x00485033, 0x0048550C), so no NEQ copy is gained (2026-12-18 ruling and its amendment accepting the Release / destructor pair under one macro). Built at f164ee5f52: 2 moves to agree_pdb.`
