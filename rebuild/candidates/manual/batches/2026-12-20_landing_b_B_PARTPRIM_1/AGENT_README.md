# B_PARTPRIM_1: the particle line and sprite primitive constructors (0x00AFE220, 0x00AFE2A0) move onto their shared headers with their PDB spellings and become pick-any homes, so PreparePrimitives binds them

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_PARTPRIM_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 1427e82796. Gated at c36870ef18: `KIT_B_PARTPRIM_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Rows 0x00AFE220 and 0x00AFE2A0 modelled the primitives locally with a `long` last parameter, so they defined
`??0CEnginePrimitiveParticleLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MJ@Z` and `??0CEnginePrimitiveParticleSprite@@QAE@_KKABVC3DVector@@ABVC2DVector@@MABVCRGBColour@@J@Z`,
while their caller NParticleEngine::CPSCRenderSprite::PreparePrimitives 0x00AFCC30 spells the PDB constructors (Ego_r.pdb, last parameter
`EEngineInterpolationSet`) and bound them to its own strong noinline same-TU copies (group 2 wrong binding, W_nonrow_copy_strong).

**Rows (3).**
- 0x00AFE220 (self respell; on B_LIST): `??0CEnginePrimitiveParticleLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MW4EEngineInterpolationSet@@@Z`
  on engine/CEnginePrimitiveParticleLine.h (opt-ins FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR for the base's id constructor and
  FABLE_RETAIL_CRGBCOLOUR for the Initialise-based colour copy, which gives retail's byte copy order). MATCH. Home form (a): inline body
  emitted as the row's pick-any COMDAT by a placement-new helper under `#pragma inline_depth(0)`.
- 0x00AFE2A0 (self respell; on B_LIST): `??0CEnginePrimitiveParticleSprite@@QAE@_KKABVC3DVector@@ABVC2DVector@@MABVCRGBColour@@W4EEngineInterpolationSet@@@Z`
  on engine/CEnginePrimitiveParticleSprite.h, the same opt-ins and home form. MATCH.
- 0x00AFCC30 (copy row; in band, not on B_LIST): its two strong noinline same-TU definitions of these constructors become `inline`
  (still noinline: the calls stay out of line, as retail's 0x00AFD992 / 0x00AFDF34 calls). The copies it still emits are pick-any and
  comdat_cmp IDENTICAL to the homes'; the object is otherwise unchanged (HAND map lines with old = new admit the row). RELOCATION_MATCH
  under its `/d2inlT1537` flag, the same pk_all lines as HEAD. 0x00B03CA0 already carries an inline (pick-any) copy of the line
  constructor, comdat_cmp IDENTICAL to the new home's; untouched.

**Headers.** None changed (both headers already declare the PDB constructors).

**Table.** No line: the old self spellings had no table entry and no other binder.

**Link items cleared (2 addresses, group 2 wrong binding).** 0x00AFE220, 0x00AFE2A0.

**Home changes.** 0x00AFE220 and 0x00AFE2A0 become pick-any homes (form (a), inline + inline_depth(0) placement-new helper); the strong
copies in 0x00AFCC30 become pick-any copies, comdat_cmp IDENTICAL (no copy retired). REVIEW: inline_depth(0) scaffold.

**Rows touched that are in band, not on B_LIST.** 0x00AFCC30 (the binder that carried strong copies); no pause file lists it.

**Moves.** See EXPECTED_MOVES.tsv.

**Left.** 0 lines.

## Landing
- Queue subject: `land: the particle line and sprite primitive constructors 0x00AFE220 / 0x00AFE2A0 move onto their shared headers with their PDB spellings as pick-any homes, and PreparePrimitives 0x00AFCC30's strong copies become inline, 3 rows (B kit B_PARTPRIM_1)`
- Body: `Link-first group 2 (account B, B2): both constructor rows were local models with a long last parameter, while 0x00AFCC30 spelled the PDB constructors and bound its own strong same-TU copies. The rows now use engine/CEnginePrimitiveParticleLine.h / ...Sprite.h (MATCH) as form (a) homes (inline + inline_depth(0) placement-new helper), and 0x00AFCC30's copies become inline (pick-any, comdat_cmp IDENTICAL). Built at 1427e82796.`
