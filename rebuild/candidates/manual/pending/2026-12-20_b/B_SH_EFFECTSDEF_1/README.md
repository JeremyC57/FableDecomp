# B_SH_EFFECTSDEF_1: eight callers of CSpecialEffectsDef lose their own copies of GetEffectFromString and GetSubDef

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SH_EFFECTSDEF_1.tsv`, `logs/edits.patch`).
Built at 762b590914. Gated at 3553120985.

**Problem.** The rows define `CSpecialEffectsDef::GetEffectFromString` 0x00669D30 and `CDefClassBase::GetSubDef<CSpecialEffectsDef>` 0x00669580 themselves, as strong stand-in bodies on row-local models (0x008DDAD0: as a pick-any
copy that differs from the home). A link meets the functions twice.

**Change.** The def classes come from the shared headers. GetSubDef's shared body is visible and out of line, so the row emits a pick-any copy with the PDB name. GetEffectFromString is declared only: no row here emits it any more.

| Row | Function | Remark |
|---|---|---|
| 0x008B8D30 | CCreatureAction_ScreamerDie::Initialise | |
| 0x008C0EA0 | CCreatureAction_JackDeathInto::Initialise | |
| 0x008C0FB0 | CCreatureAction_JackFloatUp::PerformAction | two call sites |
| 0x008C4170 | CCreatureAction_ScorpionKingDeath::Initialise | |
| 0x008C87A0 | CCreatureAction_BanditKingStuckGetHit::Initialise | |
| 0x008EC320 | CCreatureAction_UndeadReturnToEarth::Initialise | both lookups in one condition, as the landed 0x008B9F20 has them |
| 0x008DDAD0 | CModeThunderLightningStorm::CreateLightningBeams | see below |
| 0x0080FAD0 | CTCNymph::FrameUpdate | its two stand-in bodies were unused and go; retail calls neither here |

**0x008DDAD0.** Retail calls GetEffectFromString at the first site and has it expanded at the second (link-time code generation). With the member visible, the row emitted a copy that differs from the home. Now the member is declared only and
the second site takes the same body through a file-local forced-inline helper, marked as scaffolding in the row. The compiler flag `/d2inlT65` stays.

**Header edit (1).** `engine/CSpecialEffectsDef.h` gets the opt-in `FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_DECL_ONLY`, off by default, used only by 0x008DDAD0. The builder compared all 108 includers: the only one that differs is that row.

**Names.** Both functions are in Ego_r.pdb and FableWin.pdb. No self changes. Both homes are pick-any at HEAD and are not edited.

**Copies.** `logs/ALLCOPIES.txt`: the rows' objects emit 18 copies of functions that have a landed home and that HEAD's object lacks or has otherwise; all 18 are IDENTICAL to the home (bytes, relocation names, selection).

**What stays open.** The other callers with an own copy are in B_SH_EFFECTSDEF_2 (35 rows, visible body), which lands after this kit. The old spellings of 0x00669580 keep their table lines until then.

**EXPECTED_MOVES (0).** None: those spellings are still bound by the rows of B_SH_EFFECTSDEF_2.

**Rows without a respelt symbol (2).** 0x0080FAD0 and 0x008DDAD0 change text or copies only; their names stay (`logs/HAND.tsv`; the unchanged names are dropped from RENAMED.tsv, they are not retired).

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_SH_EFFECTSDEF_1, eight callers of CSpecialEffectsDef lose their own copies of GetEffectFromString and GetSubDef
- Body: 8 rows. The def classes come from the shared headers; GetEffectFromString 0x00669D30 is declared only, GetSubDef 0x00669580 is a pick-any copy equal to its home. One header opt-in, off by default, used by 0x008DDAD0 only.
