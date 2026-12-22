# B_GETSUBDEF_1: GetSubDef<CAppearanceDef> and GetSubDef<CAugmentationDef> become one shared pick-any body each, and every row that defined its own copy uses it

Account B link-first kit (B7, strong-copy rows). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_GETSUBDEF_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 7b3722b940. Gated at 6ddde2cc23.
The build ran with an untracked copy of the builder that differs in one point: its copy check reads the kit's two corrected self names (0x00834CD0, 0x0041CCE4), as gate step 5 does after step 3. The gate is the stock one.

**Problem.** The homes 0x0042B0A2 and 0x0042B248 are strong explicit specialisations, and thirteen landed rows define a strong body of the same function on their own models (two of them both). A link gets the function more than once.

**Fix.** Both homes become pick-any (rule 3, below); the callers use the shared headers with their size-mode opt-ins, so every copy is the home's.

**Rows (25).**

| Group | Rows | What changes |
|---|---|---|
| Home GetSubDef<CAppearanceDef> | 0x0042B0A2 | shared body of engine/CDefClassBase_GetSubDef.h, address taken in a helper of this file |
| Its callers | 0x004BFD10 0x005B37F7 0x005CD767 0x007306C0 0x00730C00 0x00730DD0 0x007502D0 0x00779D20 | shared template instead of a stand-in |
| Its other definers | 0x004BFC50 0x0077BEC0 0x0077C160 0x00861E60 | the same. 0x0077C160 and 0x00861E60 are ports of the function to the shared headers |
| Both homes' definer | 0x0041E6D3 | its two local specialisations and three local models go |
| Home GetSubDef<CAugmentationDef> | 0x0042B248 | inline specialisation, address taken in a helper of this file |
| Its callers | 0x00766140 0x00766260 0x00766330 0x00766400 0x007677E0 0x00839100 | shared body; in 0x007677E0 and 0x00839100 only two opt-in lines are added |
| Two query members | 0x00766050 0x007660C0 | PDB spelling (the parameter is EObjectAugmentationType) and pick-any, see below |
| Witness of the real `??_GCAnimFilterBase` | 0x0070B4D0 | two opt-in lines, see below |
| Corrected self name | 0x00834CD0 | `??_GCAnimFilterAnyGroup`, see below |

**Header edits (2), opt-ins only, off by default.** No other row defines either macro, so every other includer compiles as before (gate: HDR_AS_HEAD).
- engine/CAugmentationDef.h `FABLE_RETAIL_CAUGMENTATIONDEF_STATGETTYPENAME`: the inline StatGetTypeName body, which the home expands.
- engine/CTCObjectAugmentations.h `FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_QUERIES`: declarations of four const query members in their PDB spelling.

**Home changes, strong -> pick-any (4).** Each copy the kit's rows emit is IDENTICAL to its home in the kit (`logs/ALLCOPIES.txt`); the homes' own code, size and relocations are HEAD's, only the selection changes.
- 0x0042B0A2 and 0x0042B248: template specialisations that several landed objects emit.
- 0x00766050 and 0x007660C0: inline members whose bodies 0x007677E0 emits (0x00839100 emits the first).

**Landed copies outside the kit.** The new-self check read 769 candidate objects for the kit's 16 new selves: 474 define one, 347 of those copies are IDENTICAL to the home. The other 127 differ, all of them deleting destructors of the animation
filters, and they are the same copies at HEAD (listed under "The animation filters' deleting destructors"). No outside copy of the four homes above differs.

**0x0077C160** also binds the vector's growth function 0x007091A0 by its real name now and takes its own PDB name (GetMeshesUsed with the std::vector parameter; Ego_r.pdb and FableWin.pdb), and its copies of 0x007091A0, 0x004C2AD0 and 0x007080D0 equal retail. It keeps its local models of CThing, CTCBase and the two appearance classes (HEAD's; the shared class does not declare GetMeshesUsed).
**0x00861E60** has no local model left except CThingCreatureBase. Two vector copies that already differ from their homes at HEAD (0x005E1420, 0x005E1EB0) are IDENTICAL to HEAD's.
**0x0077BEC0** keeps three copies that already differ at HEAD (0x00485033, 0x0048550C, 0x0041C500).

**The animation filters' deleting destructors.**
- 0x00834CD0 was named `??_GCAnimFilterBase`. **That name was wrong; it is `??_GCAnimFilterAnyGroup@@UAEPAXI@Z`.** Its only stored address is slot 2 of the vftable 0x0127261C, whose RTTI name is .?AVCAnimFilterAnyGroup@@; Ego_r.pdb 0x0053C3D0
  (31 bytes, thing_ai_creature.obj) and FableWin.pdb 0x01D76170 name it. Manifest, catalog and labels already said so. The row is on engine/CAnimFilterAnyGroup.h, same bytes, its test respelt with it.
- 0x0041CCE4, slot 2 of 0x0122FFCC and 29 bytes, is the real `??_GCAnimFilterBase`. It gets its missing self_symbols.tsv line; its file is not edited. The kit's rows emit the IDENTICAL copy.
- 0x0070B4D0 (CTCAnimationComplex::OnCreate) is the row the binding table names as the witness of 0x0041CCE4. It takes two existing opt-ins (FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27, FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY): the function keeps its bytes,
  and its deleting destructors of CAnimFilterBase and CAnimFilterNoGroup (0x00429A45) are the homes'.
- **Outside copies (Differing-definer rule, EXTRA_RULES).** 126 landed rows outside the kit emit a `??_GCAnimFilterBase` that differs from 0x0041CCE4 (29 bytes): 116 of 31 bytes (speed mode), 6 of 30, 3 of 32 and 1 of 28. 0x008350D0 also emits a
  `??_GCAnimFilterAnyGroup` that differs from 0x00834CD0. `logs/ANIMFILTER_EMITTERS.tsv` names every one, `logs/ANIMFILTER_CMP.txt` has a comdat_cmp of one copy of each size. In each object only the vftable refers to the copy. They emitted the same
  copies at HEAD; this kit adds the correct home and does not edit them. Until now they read EQ against the wrong home; from now on they read NEQ. The B_ANIMFILTER kits make them identical.
- Link order: two of these emitters (0x00863110, 0x008CC310) stand before 0x0041CCE4 in the catalog, so a link takes a copy of theirs. It is the same at HEAD; the link gets no worse, and no better until those kits land.

**One table line for another kit.** `?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCScorpionKingBattleDef@@@@@Z` at 0x008C5A50 leaves the binding table. Its witness 0x008DA2E0 was respelt by B_SH_EFFECTSDEF_2, so no landed row binds that spelling any
more. It moves 0x008C5A50; no row of this kit is involved. This kit lands after B_SH_EFFECTSDEF_2.

**Copies.** `logs/ALLCOPIES.txt`: 93 copies of landed homes change against HEAD, all 93 are IDENTICAL to the home (bytes, relocation names, selection).

**Names.** GetSubDef<CAppearanceDef>, GetSubDef<CAugmentationDef>, HasCombinationOfAugmentations, HasAugmentationOfType and both destructors are in Ego_r.pdb and FableWin.pdb.

**EXPECTED_MOVES (8).**
- split_fixable to agree_pdb: 0x0042B0A2, 0x0042B248, 0x005DC340, 0x00766050, 0x007660C0, 0x008C5A50.
- agree_unverified to agree_pdb: 0x0077C160.
- rtti_conflict to agree_pdb: 0x00834CD0.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged except 0x00834CD0's (class name).

## Landing

- Queue subject: land: B_GETSUBDEF_1, GetSubDef<CAppearanceDef> and GetSubDef<CAugmentationDef> become one shared body each, 25 rows, 8 tracker moves
- Body: 25 rows, two add-only header opt-ins (CAugmentationDef.h, CTCObjectAugmentations.h), four homes strong to pick-any. 0x00834CD0 is ??_GCAnimFilterAnyGroup, 0x0041CCE4 the real ??_GCAnimFilterBase. Lands after B_SH_EFFECTSDEF_2.
