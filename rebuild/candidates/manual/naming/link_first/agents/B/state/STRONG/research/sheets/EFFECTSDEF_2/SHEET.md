# EFFECTSDEF_2: CSpecialEffectsDef callers that need the visible body, and the strong copies of GetSubDef<CSpecialEffectsDef> (after EFFECTSDEF_1)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00669d30 public: bool __thiscall CSpecialEffectsDef::GetEffectFromString(class CCharString const &, long &) const. Right name, NO edit: its object at HEAD is already pick-any (selection 2, 100 bytes; read). No home edit is needed in either kit; the stops came from the strong copies in the callers.
- 00669580 public: bool __thiscall CDefClassBase::GetSubDef<class CSpecialEffectsDef>(class CDefPointer<class CSpecialEffectsDef const> *) const. Right name, NO edit: pick-any at HEAD (182 bytes; read).
## Rows to edit (22; symbols, drafts and opt-ins: rows.tsv)
- 008c9fe0: SR10's recipe, graded. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 00667450: its strong 00669580 and 00669D30 go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 0079acc0: SR8's recipe, graded (GETDEF_CBRAINDEF lists the same edit). Visible body. Its strong 00669580, 00669D30 and GetDef<CBrainDef> 0079BD80 go. Emits 00669D30 and 00669580, both pick-any.
- 0079b6f0: its strong 00669580 and 00669D30 go. Declared only. Emits 00669580 pick-any, no 00669D30.
- 007dd540: its strong 00669580 goes, shared body. 00669D30 as at HEAD (visible, pick-any). Emits 00669D30 and 00669580, both pick-any.
- 007fb6a0: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 007fb870: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 007fbe50: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 0080f5e0: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 0080f870: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 00845350: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008455c0: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008c1f70: recipe of GETSUBDEF_CENTITYSOUNDDEF with CSOUNDMAP_SHARED_CSOUNDPAIR (B6's copy), graded. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008c4b80: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008c9a40: one word: its specialization of 00669580 becomes `inline`, so strong becomes pick-any. Local models stay. Emits 00669580 pick-any, no 00669D30.
- 008ca310: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008d9870: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008dacb0: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008db620: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008dec80: its strong 00669580 goes, shared body. 00669D30 as at HEAD (visible, pick-any). Emits 00669D30 and 00669580, both pick-any.
- 008e7a00: local def models go. Visible body. Emits 00669D30 and 00669580, both pick-any.
- 008eacb0: its strong 00669580 goes, shared body. Never had a body of 00669D30. Emits 00669580 pick-any, no 00669D30.
## Header edits
- none: all opt-ins exist
## Settled, do not decide again
- One kit: 15 rows turn their copy of 00669D30 from strong to pick-any (00667450 and 0079b6f0 drop theirs), so step 6b stops while one strong definer is outside. EFFECTSDEF_1 removes the other 13 and the used, different copy in 008ddad0. Without them this kit stops.
- The same holds for 00669580: seven landed rows define the right name strongly (00667450 0079acc0 0079b6f0 007dd540 008c9a40 008dec80 008eacb0); they are all here. Four of them were not in the coordinator's lists.
- Visible body needed (read from retail): the slot of the effect index is reused while the index still lives, or the index stays in a register across calls. Then FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY; landed 008c4cb0 and 007a9fe0 match so.
- Drafts follow those two. Recipes: 0079acc0 (SR8), 008c9fe0 (SR10), 008c1f70 (B6). 008c1f70 needs the home edit of 0065f604 (B_SOUNDDEF_1) landed.
## Read or inferred, other groups
- Step 6b will compare every landed pick-any copy of both homes. For 00669D30 the earlier pre-check found only 008ddad0 different. For 00669580, 14 copies were compared, all equal; the others have no object at hand. Look first at 0079cc80 0079d7e0 0079dcc0 007941d0 007af0f0, which hold a GetSubDef body of their own.
- If one of them differs: leave the specialization of 00669580 in the seven rows as it is (HEAD debt, no selection change) and land only the 00669D30 part; 008c9a40, 008dec80, 007dd540 and 008eacb0 then leave the kit.
- If a shared body of 00669580 changes a row, write `template<> inline __declspec(noinline)` before the old specialization instead, as in 008c9a40.
- STAFFEFFECT, TREE_ITER_NE and PLACEMENT_2 name some of these rows without editing them.
- Row text: the comments above the old stand-in bodies ("Stand-in body ...", "Shape: ... stand-in") no longer hold; delete them. Each row's test holds a copy of the row text.
- Read: retail bytes, sources, objects at hand. Inferred: that the drafts compile and match.

STATUS: READY TO TRY (compile the 22 rows; can be built now, lands after EFFECTSDEF_1)
