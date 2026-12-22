# EFFECTSDEF_1: CSpecialEffectsDef callers whose code does not need the body of GetEffectFromString (lands first, alone)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00669d30 public: bool __thiscall CSpecialEffectsDef::GetEffectFromString(class CCharString const &, long &) const. Right name, NO edit: its object at HEAD is already pick-any (selection 2, 100 bytes; read). No home edit is needed in either kit; the stops came from the strong copies in the callers.
- 00669580 public: bool __thiscall CDefClassBase::GetSubDef<class CSpecialEffectsDef>(class CDefPointer<class CSpecialEffectsDef const> *) const. Right name, NO edit: pick-any at HEAD (182 bytes; read).
## Rows to edit (21; symbols, drafts and opt-ins: rows.tsv)
- 007317d0: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 007af0f0: only its strong GetEffectFromString line goes. Declared only. Keeps its own GetSubDef template (right name, pick-any): compare that copy with 00669580
- 007f0b10: local def models go; the effect index gets its own block. Declared only. Emits 00669580 pick-any, no 00669D30.
- 007fbb00: local def models and the local interface map go (engine/CVectorMap.h). Declared only. Emits 00669580 pick-any, no 00669D30.
- 008b74d0: local def models and GetSubDefRaw go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008b8d30: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c0ea0: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c0fb0: local def models go. Declared only (two sites). Emits 00669580 pick-any, no 00669D30.
- 008c4170: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c8180: local def models go; the effect index was already in its own block. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c8380: local def models go; the effect index was already in its own block. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c8550: local def models go; the effect index gets its own block. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008c87a0: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008cb940: recipe of sheet summoner without the visible-body opt-in. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008d9e30: recipe of sheet scorpion without the visible-body opt-in. Declared only (two sites). Emits 00669580 pick-any, no 00669D30.
- 008da0f0: local def models and CDefinitionManager go. Declared only. Keeps its stand-in GetDef<CThingObjectDef> body (HEAD debt). Emits 00669580 pick-any, no 00669D30.
- 008ddad0: first site calls the declared member; second site takes the same body from a row-local forced inline helper (scaffolding). Its 86-byte copy of 00669D30 goes. Emits 00669580 pick-any, no 00669D30.
- 008ddd70: B7's source plus the new declaration-only opt-in (it uses the SKYBEAM form). Declared only. Emits 00669580 pick-any, no 00669D30.
- 008ec260: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 008ec320: local def models go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 0080fad0: its two unused stand-in bodies (GetSubDef, GetEffectFromString) and their declarations go. Retail calls neither here (read). Emits neither; no shared header
## Header edits
- header.patch (add-only, off by default): FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_DECL_ONLY for the FABLE_RETAIL_SKYBEAM_ORIGINAL form. Used by 008ddd70 and 008ddad0. The default form is declared only already, as long as FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY is left out.
## Settled, do not decide again
- No row here emits 00669D30, so step 6b has nothing to compare for it, whatever the other rows still hold. Every row can land alone.
- Declared only is enough when retail does not reuse the stack slot of the effect index while the index lives (read per row from the retail bytes). Where the slot is reused later, the index stands in its own block: landed 008b8d30 and 008c87a0 match so.
- The body of GetSubDef must be visible (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE): the callers keep the def pointer in a register. FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY goes with it (ruling in engine/CDefPointer.h).
- Drafts follow landed 008c4cb0, 007a9fe0 and 007c8de0: shared def headers, the row's other local models stay; CThing +0x70 is a CDefPointer where retail counts a copy.
- 008cb940 replaces that row of summoner, 008d9e30 that row of scorpion, 008ddd70 the row taken out of B_STRONG_33.
## Read or inferred, other groups
- If a row does not match declared only, move it to EFFECTSDEF_2 with FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY. A row that leaves this kit must be in EFFECTSDEF_2, because no strong copy may remain when that one lands.
- 008ddad0 is the least certain: /d2inlT65 was fitted with the member as inline candidate; the budget may need a new value. Its copy differs and is used, so it must be out before EFFECTSDEF_2; if it does not match, stop and report.
- 008b74d0: the landed text worked around a declared-only GetSubDef; the draft is the plain form (inferred).
- Row text: the comments above the old stand-in bodies ("Stand-in body ...", "Shape: ... stand-in") no longer hold; delete them. Each row's test holds a copy of the row text.
- Read: retail bytes, sources, objects at hand. Inferred: that the drafts compile and match; nothing was compiled, including the three changed recipes.

STATUS: READY TO TRY (compile the 21 rows; compare the copy of 00669580 in each, and in 007af0f0)
