# HDR_DEFS
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 007923c0 (speed, 104 bytes): `public: bool __thiscall CDefinitionManager::GetDef<CMessageEventDef>(CCharString const &, CDefPointer<CMessageEventDef const> *) const`. Sources: FableWin; 9 landed binders. GetDef<CMessageEventDef>(const CCharString&, ..): binders use a GETDEF_NAME body, visible on purpose (register reload). Compare first; do not switch to declaration only without the leaf compare
- 00789238 (size, 178 bytes): `public: __thiscall CHitParameters::CHitParameters(NHitLocations::CHitLocation *, CThing *, CThing *, C3DVector const &, C3DVector const &, bool, bool, bool, bool)`. Sources: Ego_r/FableWin; 17 landed binders. CHitParameters hit constructor; binders with FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR_BODY emit a noinline copy, those with _HIT_CTOR only do not
- 0065f7b4 (size, 162 bytes): `public: bool __thiscall CDefClassBase::GetSubDef<CCrateStackDef>(CDefPointer<CCrateStackDef const> *) const`. Sources: Ego_r/FableWin; 2 landed binders. Self right. GetSubDef<CCrateStackDef>, size home. 007b7140 has its own stand-in body (FindSubDef_CDefClassBase_GetSubDef): replace it by engine/CDefClassBase_GetSubDef.h
- 008e3240 (speed, 182 bytes): `public: bool __thiscall CDefClassBase::GetSubDef<CThunderBattleDef>(CDefPointer<CThunderBattleDef const> *) const`. Sources: Ego_r/FableWin; 2 landed binders. Self right. GetSubDef<CThunderBattleDef>: 0096c2e0 uses an invented class UCThunderDef and a CThunderDef** argument: respell to CThunderBattleDef and CDefPointer
## Order
- 0078fd60 and 00795300 settle two names each (007923c0 and 00789238). 00943cf0 is edited in HDR_OVERFLOW_1.
## Rows: 21 at most to edit (4 certain, 11 only if the compare differs, 6 mode mismatch)
- certain: 00789238 007923c0 007b7140 0096c2e0
- compare first, likely no edit: 00659c7e 0078fd60 00795300 007c81f0 00832e60 00849140 00909070 00936c70 009378f0 00958840 0097fea0
- mode mismatch, edit: 0078d250 007a4660 007a56b0 007a7d20 007be0f9 00854dd0
- measured equal, NO edit: 007c3220 008dcc80 008dd7e0
- switches used: none. Define before the first include of that header.
- edited elsewhere: 00943cf0 in HDR_OVERFLOW_1
- have a claim line, ask first: 0078d250
- also named in a kit or older sheet: 0078fd60 (GETDEF_CHEROABILITYDEF rumble), 00795300 (GETDEF_CHEROABILITYDEF rumble), 007a4660 (GETDEF_CHEROABILITYDEF PUSHBACK_IPTR rumble), 007a56b0 (GETDEF_CHEROABILITYDEF), 007a7d20 (GETDEF_CHEROABILITYDEF UNIT_0066bc10), 007be0f9 (GETDEF_CHEROABILITYDEF), 00936c70 (LISTDTOR)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 2 homes and the edited binders)
