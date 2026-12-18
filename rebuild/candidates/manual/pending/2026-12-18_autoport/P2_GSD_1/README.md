# Kit P2_GSD_1: three GetSubDef<T> instances lose their last stand-in callers, 3 rows, 3 tracker moves

Producer P2 (PLAN6, lane C units), queue unit group:GetSubDef<>() (symbol-map unit 003). Built at facaa7c969 with `respell_batch.py prep` /
`build --headers` (3 rows proven, 3 renames, 3 leafeq, 4 table lines, 0 left).

Each row called a CDefClassBase::GetSubDef<T> instance (a landed template-instance home) through a generated row-local stand-in. It now
calls the shared member template declared by engine/CDefClassBase.h, in the 0x007EF700 CTCDecapitation::OnCreate form:
`ParentThing->PeekBaseDef().GetSubDef(&PDef)` with engine/CThing.h and engine/CThingBaseDef.h. The template is declaration-only (no body
opt-in), so no row emits a GetSubDef copy; the only gained pick-any copies are 10 unreached inline-helper COMDATs (PeekBaseDef, CDefPointer ??D / Get / ctor; gate step 5 NOHOME_gained, 0 stopping). Leaf EQ for all three (LEAFEQ.tsv); the tests are unchanged.

- **0x007E1DF0 CTCCarriedActionUseRead::OnCreate** (binder of 0x005DA3C0). Was `?Register_005da3c0@CRegistry@@QAEXPAUSEntry@@@Z` on
  row-local CRegistry / COwner / SEntry models. CTCCarriedActionUseRead has no shared header, so the class stays row-local but now derives
  the shared engine/CTCCarriedActionUseBase.h (RTTI .?AVCTCCarriedActionUseRead@@ : CTCCarriedActionUseBase, ghidra_out/rtti_bases.tsv)
  with the Ego_r.pdb members PDef (CDefPointer<CCarriedReadableDef const>) +0x14 and AlreadyRead +0x18 (0x1c bytes).
- **0x007F04B0 CTCResurrectionItem::OnCreate** (binder of 0x005C0CFB). Was `?Register@CRegistry@@QAEXPAUSEntry@@@Z` on the same
  generated models. No shared header either: row-local class on the shared engine/CTCBase.h (RTTI .?AVCTCResurrectionItem@@ : CTCBase)
  with the Ego_r.pdb member PDef (CDefPointer<CResurrectionItemDef const>) +0x0c (0x10 bytes).
- **0x0079C240 CTCSummonableCreature::CTCSummonableCreature(CThing&)** (binder of 0x0079C4B0). Was
  `?GetSubDef@CThingDef@@QBE_NPAUCDefPointerSummonable@@@Z` on row-local CThing / CThingDef / CDefPointerSummonable models (CThing a
  header name). Those go; PDef is the shared CDefPointer<const CSummonableCreatureDef>. The class itself stays row-local as before
  (unchanged debt: engine/CTCSummonableCreature.h models Summoner as opaque bytes and declares no constructor).
  With the shared CDefPointer (which has a destructor) the implicit ~CTCSummonableCreature no longer folded into the vftable's
  ??_G and came out as a no-home ??1 the leaf reaches (gate step 5). The class now declares the inline virtual destructor of the landed
  ??_G row 0x0079C570, so the ??_G copy is inline again and now byte-equal to retail 0x0079C570 (it was NEQ at HEAD).
  **vtgate2 (VT_ACCEPT.tsv, logs/vt_0079c240.expected).** The owner's verdict differs from HEAD only by that improvement: slot 0 ??_E goes
  from NEQ to EQ (70 bytes). Slots 8 / 13 / 21 / 22 stay BAD exactly as at HEAD (the row-local class declares no overrides). The verdict is
  recorded as accepted. This is the one point that goes beyond a written ruling; the rule text says only "unchanged or improved" (2026-12-18
  proven-virtuals rule (c)).
- **Names.** All three targets are Ego_r.pdb and FableWin.pdb spellings (DECISIONS.tsv). The T of each one matches the Ego_r member type of
  the out pointer the row passes, not the manifest's propagated label.

**Addresses taken.** 005da3c0 (binder 007e1df0), 005c0cfb (binder 007f04b0), 0079c4b0 (binder 0079c240) (lane C / P2).

**Moves (3).** 005da3c0, 005c0cfb, 0079c4b0 split_fixable -> agree_pdb.

**Left in the unit.** The other binders (0x005D9430, 0x007B8680, 0x006A2540, 0x006CF480, 0x007EF600, 0x007BD2A7, 0x0096C2E0,
0x007B7140) keep a same-TU stand-in GetSubDef body so VC7.1 knows the out slot does not escape. Declaration-only changes their leaves
(measured on 0x005D9430). The 0x005D9A10 body form (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY) gains a NEQ pick-any copy of
CDefPointer<CDefClassBase>::Release against the size-mode home 0x00485033 (27 v 24 bytes). This waits for a ruling.

## Landing
- Queue subject: `land: P2_GSD_1, three GetSubDef<T> instances lose their last stand-in callers (CTCCarriedActionUseRead and CTCResurrectionItem OnCreate, the CTCSummonableCreature constructor), 3 rows, 3 tracker moves (PLAN6 kit P2_GSD_1)`
- Body: `0x007E1DF0, 0x007F04B0 and 0x0079C240 now call the shared CDefClassBase::GetSubDef<T> template (declaration only) on the parent thing's base def, in the 0x007EF700 form, in place of generated row-local stand-ins. The classes stay row-local on the shared CTCCarriedActionUseBase / CTCBase headers with their Ego_r PDef members. Built at facaa7c969: 3 moves to agree_pdb.`
