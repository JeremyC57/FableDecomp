# B_PRIMHANDLE_4: seventeen more rows take ~CEnginePrimitiveHandle from the shared header, so their copies equal the home

Account B link-first kit (B6), sheets PRIMITIVEHANDLE_DTOR and PRIMITIVEHANDLE_LOCAL, after B_PRIMHANDLE_1 to _3. Built at afcd46708b. Gated at 870ceacb32. Two add-only header opt-ins.

**Problem.** The objects of these rows hold a pick-any copy of `~CEnginePrimitiveHandle` (home 0x0041C4A0) and of its deleting destructor (home 0x0041C500) that differ from the homes: they release the primitive directly, where the home expands Clear first and then the counted pointer's destructor. The effect is the same, the bytes are not. The rows' own functions were right.
This is a cure kit for the home 0x0041C4A0, which stays strong until B_PRIMHOMES_1. There 0x0041BE50 (the constructor) and 0x0041C4A0 become pick-any, and a home may do that only when every landed copy equals it. Of the 48 rows with a differing copy, B_PRIMHANDLE_3 cured 22 and this kit cures 17.

**Fix.**
- **Fifteen rows** define the switches of engine/CEnginePrimitiveHandle.h that the homes use, as far as they were missing; nothing else in the row changes. The switches are FABLE_RETAIL_CENGINEPRIMITIVEHANDLE, its _DTOR, FABLE_RETAIL_CIVCOUNTEDPOINTER and FABLE_RETAIL_DEF_CLASS_BASE.
  Rows: 0x00641AE0 0x00727D00 0x00731EA0 0x0077B350 0x0077BA40 0x0077BEC0 0x0077C4D0 0x0079D360 0x007A6760 0x007E15C0 0x00B3ACD0 0x0121F590 0x0121F5C0 0x01229FC0 and 0x0122A010.
- **0x005814E5** (~CTCHeroStats) had its own model of the handle and its counted pointer. It now includes the shared header. It is a size unit that expands the destructor in place, so it also defines the header's forced forms (Clear, Release, the pointer's destructor and the constructor).
  The header stands under `#pragma optimize("t", on)`, because the copies of its inline functions are speed code in retail.
- **0x00BAE160** (CEnginePrimitiveManagerSprites::AddSprite) had its own models of six classes, from the counted pointee up to CEngineInternalPrimitiveSprite. All six come from the shared headers now. It fills the handle through the PDB's inline SetData, and the flag through SetNonPersistent.

**Headers.** engine/CEngineInternalPrimitiveSprite.h: opt-in `FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_CTOR`, off by default, adds the inline default constructor `CEngineInternalPrimitiveBase(7, 0x200000)`. Retail expands it in 0x00BAE160 (0x00BAE17A pushes both constants, then calls 0x00B8FF00). FableWin.pdb has this constructor (`??0CEngineInternalPrimitiveSprite@@QAE@XZ`) beside a protected one that takes the type and the layer mask (`??0CEngineInternalPrimitiveSprite@@IAE@W4EEnginePrimitiveType@@K@Z`), so the 7 is an EEnginePrimitiveType. Only 0x00BAE160 defines the opt-in, and the size assert takes the fixed line form (FABLE_STATIC_ASSERT_AT), so no other includer changes.
engine/CTCBulletTime.h: opt-in `FABLE_RETAIL_CTCBULLETTIME_DTOR_DECL`, off by default, declares the destructor (home 0x0079D110, landed). Only 0x0079D360, the constructor, defines it: the class table's deleting destructor now calls the home, and the object no longer carries its own differing copy (120 bytes at HEAD, home 444). The asserts there have the fixed line form already.

**Copies before and after** (bytes; every "after" equals its home in bytes and callees)

| Rows | Destructor 0x0041C4A0 | Deleting destructor 0x0041C500 | Clear 0x0041BE70 |
|---|---|---|---|
| the fifteen switch rows | 60 -> 93 | 81 -> 114 | none -> 57 |
| 0x005814E5 | 89 -> 93 | 108 -> 114 | none -> 57 |
| 0x00BAE160 | 84 -> 93 | 105 -> 114 | 48 -> 57 |

Copies of the constructor equal 0x0041BE50, as before.

**Names.** No row changes its name, no caller edit, no home changes its kind. 0x0041BE50 and 0x0041C4A0 stay strong; every row that holds a copy of them held one before.
The rows whose name stood only in their `// Leaf:` line get a line in self_symbols.tsv, and eight rows a line in reloc_bindings.tsv, as the builder writes them. (Account A at landing, 2026-12-23: the two lines of `_$E1` in reloc_bindings.tsv are taken out. The name exists once per file, so it can have no single address there; the self lines in self_symbols.tsv keep it.) Names and leaves are unchanged.
SELF_MULTI_OK.tsv has four lines: `_$E1` (0x0121F590, 0x0121F5C0) and `_$E2` (0x01229FC0, 0x0122A010) are compiler names of file-static initialisers and atexit functions, one per translation unit, as in the 119 rows that carry such a self at HEAD.

**Proof.** Every row grades as before, and its function equals HEAD's (LEAFEQ.tsv). The tests are unchanged.

**Copies.** Differing pick-any copies that stay in the kit rows, exactly as at HEAD and not judged in this kit:
- 0x00727D00: `??_GCCharString` (30 bytes); it differs from 0x004509F8 and 0x00CD22A4 and equals another landed home of that name.
- 0x00731EA0: the constructor `CRGBFloatColour(const CRGBColour&)` (91 bytes, home 0x0043E470).
- 0x0077B350: `??_GCEngineTextureMorph` (41, home 0x005BBBCE) and `~vector<CEngineTextureMorph>` (58, home 0x005BC0D3).
- 0x0077BEC0 and 0x0079D360: `CDefPointer<CDefClassBase>` Release (27, home 0x00485033) and destructor (27, home 0x0048550C).
- 0x0079D360 also: `CIntelligentPointer<CParticleEmitter>` deleting destructor (30, home 0x006548A5) and constructor (32, home 0x00655318) and `vector<CThingGraphicArgPasser>::_M_insert_overflow` (284, home 0x006A3950).

**Debt.** None.

**Left.**
- Seven of the other nine rows go with the kits B_MOVIE_1 (0x005482D0 0x00548530 0x00548540) and B_VTCURES_1 (0x004DC737 0x00AFB7C0 0x00B012E0 0x00B1DFD0).
- 0x006414A0 (CTCLight::DrawLight) and 0x00641C30 (OnAppearanceDraw) wait for a later kit: the object of 0x00641C30 also defines DrawLight as a strong function (as at HEAD), which must go first. After these nine B_PRIMHOMES_1 can follow.
- 0x00BACF90 (CreateInternalPrimitive) keeps its own model of the sprite; it can take the new opt-in.

**Moves.** EXPECTED_MOVES.tsv (0).

## Landing
- Queue subject: `land: 17 rows, their copies of ~CEnginePrimitiveHandle equal the home 0x0041C4A0, 0 tracker moves`
- Body: `Link-first (account B, B6, kit B_PRIMHANDLE_4): seventeen rows take the primitive handle from the shared header with the switches its homes use, so the copies of its destructor and deleting destructor in their objects are the homes' bytes. Leaves unchanged; one add-only opt-in each in engine/CEngineInternalPrimitiveSprite.h and engine/CTCBulletTime.h, no name change. Built at afcd46708b.`
