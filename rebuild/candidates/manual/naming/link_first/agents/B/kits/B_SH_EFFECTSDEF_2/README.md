**LANDS AFTER B_SH_EFFECTSDEF_1** (gated; this kit is gated on FullDecomp with its stage applied).

# B_SH_EFFECTSDEF_2: 36 callers of CSpecialEffectsDef use the shared bodies of GetEffectFromString and GetSubDef, so both functions have one definition

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SH_EFFECTSDEF_2.tsv`, `logs/edits.patch`).
Built at 34a6925154 with B_SH_EFFECTSDEF_1 applied. Gated at f057fba459 with B_SH_EFFECTSDEF_1 applied.

**Problem.** After B_SH_EFFECTSDEF_1 these rows are the last ones that define `CSpecialEffectsDef::GetEffectFromString` 0x00669D30 or `CDefClassBase::GetSubDef<CSpecialEffectsDef>` 0x00669580 as strong bodies of their own, most of them
stand-ins on row-local models. A link meets both functions many times. The copies have to change together, because a pick-any copy may not stand beside a strong one; hence 36 rows in one kit.

**Change.** The def classes come from the shared headers. The shared bodies of both functions are visible and out of line, so each row emits pick-any copies with the PDB names, equal to the homes. No header edit.

| Rows | Form |
|---|---|
| 0x00667450 0x007317D0 0x007F0B10 0x007FB6A0 0x007FB870 0x007FBB00 0x007FBE50 0x0080F5E0 0x0080F870 0x00845350 0x008455C0 0x008B74D0 0x008C4B80 0x008C8180 0x008C8380 0x008C8550 0x008C9FE0 0x008CA310 0x008D9870 0x008DA0F0 0x008DACB0 0x008DB620 0x008E7A00 0x008EC260 | local def models and stand-in bodies go; shared headers |
| 0x007DD540 0x008DEC80 0x008EACB0 | only their strong GetSubDef goes |
| 0x0079DCC0 | its differing stand-in copy of GetSubDef goes (see below); GetEffectFromString is declared only |
| 0x0079B6F0 | GetEffectFromString is declared only, retail does not need the body here |
| 0x0079ACC0 | also its strong GetDef<CBrainDef> goes |
| 0x008C1F70 | also GetSubDef<CEntitySoundDef> 0x0065F604, pick-any since B_SOUNDDEF_1 |
| 0x008CB940 | whole row on the shared headers; also GetSubDef<CSummonerDef> 0x008CBFF0, PeekWorld 0x00692950 and CTCDExplosion::Create 0x0080C460 |
| 0x008D9E30 | whole row on the shared headers; also GetSubDef<CScorpionKingBattleDef> 0x008C5A50 and GetDummyObject 0x004C08C0 |
| 0x008DDD70 | whole row on the shared headers; also GetAllThingsInRoughArea<CThingAICreature, HasDefGlobalIndex> 0x008E3EB0 |
| 0x007AF0F0 0x008C9A40 | keep the class models they have at HEAD; their own bodies become pick-any and equal to the homes |

**Why 0x0079DCC0 is in the kit.** The research sheet listed it as "nothing: already uses the right name". The name was right, the body was not: its pick-any copy of 0x00669580 was a stand-in (FindDef_s7r_0, ReleaseDef_s7) with other bytes.
Seven rows of this kit turn their strong copy of 0x00669580 pick-any, and step 6b then stops on that pair. The row now uses the shared headers in the form of 0x008EC320 (B_SH_EFFECTSDEF_1): GetSubDef visible and equal to the home,
GetEffectFromString declared only.

0x008C9FE0 also held a strong stand-in of CTCDParticleEmitter::AttachToThing 0x006E0BE0; the row matches without it, so it goes.

**Names.** All functions above are in Ego_r.pdb, FableWin.pdb or both. No self changes. Both homes are pick-any at HEAD and are not edited.

**Copies.** `logs/ALLCOPIES.txt`: the rows' objects emit 214 copies of functions that have a landed home and that HEAD's object lacks or has otherwise; all 214 are IDENTICAL to the home (bytes, relocation names, selection).

**What stays open.** 0x008DA0F0 keeps its strong stand-in of GetDef<CThingObjectDef> 0x0042B040, and 0x00667450 its differing copy of IS_THING_ALIVE 0x0040DCE0; both are HEAD's, unchanged.

**EXPECTED_MOVES (4).**
- split_fixable to agree_pdb: 0x00669580, 0x00692950, 0x008CBFF0, 0x008E3EB0.
Nothing gets worse.

**Rows without a respelt symbol (11).** 0x00667450 0x007317D0 0x0079ACC0 0x0079B6F0 0x0079DCC0 0x007AF0F0 0x007DD540 0x008C9A40 0x008C9FE0 0x008DEC80 0x008EACB0 change text, selection or copies only; their names stay (`logs/HAND.tsv`;
the unchanged names are dropped from RENAMED.tsv, they are not retired).

**Two gate runs.** The first run (at 3e03a12833 with B_SH_EFFECTSDEF_1 applied; `logs/land_check_run1_stopped.log`) passed steps 0 to 8 and stopped in step 9, the booking. The cause was the builder's tree, a sparse checkout without
`pending/2026-12-10_codex_pass32/RESERVED.tsv`, which c32book.py reads. The file was added to that tree; no file of the kit's content and no gate script changed. The second run is a full one from step 0 (`logs/land_check.log`).

**Tests.** The rows' landed tests, unchanged.

## Landing

- LANDS AFTER B_SH_EFFECTSDEF_1
- Queue subject: land: B_SH_EFFECTSDEF_2, 36 callers of CSpecialEffectsDef use the shared bodies of GetEffectFromString and GetSubDef, 4 tracker moves
- Body: 36 rows. No landed row defines 0x00669D30 or 0x00669580 strongly any more; every copy is pick-any and equal to its home. No header edit, no self changes. Needs B_SH_EFFECTSDEF_1 (other callers); B_SOUNDDEF_1 (0x0065F604 pick-any) has landed.
