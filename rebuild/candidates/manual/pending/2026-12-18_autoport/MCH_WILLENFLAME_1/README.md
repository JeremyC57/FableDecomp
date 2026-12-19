# MCH_WILLENFLAME_1: CTCWillEnflame::FrameUpdate 0x007A4660 (the last missing-code hold, solved)

Gated KIT_MCH_WILLENFLAME_1_GATES_PASS on origin/FullDecomp 4a49f74009 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- header equivalence: 3 includers of the replaced header, 1 differs (the kit row only);
- pk_all EQ 26, NOADDR 157, NEQ 0; PK_DEBT 2 copies object-identical to the landed emitter 0x0097F3A0; no-home copies 0 stopping;
- vtgate2 1/1 OK; 0 LNK2005; moves 1, expected 1 (007a4660 - -> agree_pdb);
- header policy 0 gained warnings, 4 notes (HDR_GATE: the local CTCWillEnflame class and the test's models).

| Address | Row | Grade (local) |
|---|---|---|
| 0x007A4660 | CTCWillEnflame::FrameUpdate (the CTCBase::FrameUpdate override) | RELOCATION_MATCH, 2284 bytes, test PASS |

## What made it match
- The hold (MC2, MCH, MCHb, MCHc: about 100 shapes) was one instruction: the object loop's OnHit argument `lea ecx,[esp+7Ch]` (retail 0x007A4D4D)
  scheduled after the CreateParticleEffectOnHit store and the vtable load. Retail puts it first.
- The owner's willable lead, step 1, shows the test is not the lever. Retail 0x007A4C36 is `mov ecx,esi / call 0x007E45D0 / test al,al /
  jne 0x007A4E4E`, an out-of-line call to the landed CTCWillResponse::IsThingNotBloodyWillableAtAll, which is defined in tc_will_response.cpp
  line 257 (FableWin.pdb module stream 372; FableWin 0x02797F90). No inline body, return shape or macro can be varied at the call site. Retail's
  OnHit slot (+0x104, against +0x110 in both PDB builds) already comes from the shared-header opt-ins, so there is no lever there either.
- The lever is in the inlines between that test and the setter. Every FableWin /Od callee of lines 252-260 was followed (operator-, Normalise
  0x01ACDFD0, GFSqr 0x01ACE080, GFFastOneOverSqrt 0x01ACE0A0, the setter 0x02682440); there is no branch in any of them. The two expanded
  vector inlines (the object loop's reciprocal root is retail 0x007A4C82..0x007A4CE2) decide where VC7.1 schedules the OnHit setup. The row
  uses the donor's text of both through existing C3DVector.h opt-ins:
  - Normalise as `GFFastOneOverSqrt(GFSqr(X)+GFSqr(Y)+GFSqr(Z))`, FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER (as FableWin 0x01ACDFD0);
  - GFFastOneOverSqrt as the `TFloatIntUnion seed` / `n` / `r` body, FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION +
    FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26 (as FableWin 0x01ACE0A0).
  With them the row is RELOCATION_MATCH (k6/A8).
- FITTED, for the coordinator to rule on: this is a no-code spelling that moves VC7.1's scheduling, the mechanism of the header's
  GFFASTONEOVERSQRT_NEWTON_* opt-ins. It is the donor's text, but not a proven retail body. Several header spellings match:
  - A5: FABLE_RETAIL_EPIC_SPELL_ROOT_PASS31 alone (precedent 0x0096AC20);
  - A6: ORIGINAL_UNION + MESH_DUMMY_INVERSE_STEP_PASS26;
  - A7: NEWTON_SQUARE_PAREN + NORMALISE_SQUARE_HELPER + NORMALISE_GROUPED_SUM, the exact set of the landed sibling epic-spell FrameUpdates
    CTCUnholyPower 0x00795300 and CTCDivineWrath 0x0078FD60;
  - A8: the set used here.
  Three spellings leave the residue: A1 SQUARE_HELPER alone, A2 + ORIGINAL_UNION with the default union body, A3 + its SQUARE_PAREN_PASS26.
  The row has no label, no added statement, no asm and no volatile.
- Source: the MC2 near-miss with the FableWin.pdb statement list, scopes and local names (parent_creature, targetpos, search_radius,
  search_area, it / endit, something, direction, point_of_hit, hit_param, pobjectsomething, ptc_entity_events, ptc_burnt_effect,
  ptc_spec_abils); with them it still matches (k6/n2). PlaySoundW is declared public, as the landed 0x007A4520 and both PDBs spell it
  (`?PlaySoundW@CTCWillEnflame@@QAEXXZ`); the near-miss had it private.

- Existing opt-ins for the template copies (bytes of the row unchanged): FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS and
  FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS, the sets the landed owners 0x00792E50 / 0x007A5190 define, so this TU's pick-any
  GetAllThingsInRoughArea copies grade EQ (without them the stat-type mask is `and ecx,3` against retail `and ecx,807h`).
- PK_DEBT (2): ?Release / ??1 of CDefPointer<CDefClassBase>, object-identical to the landed emitter 0x0097F3A0 (as MC2_FP_1).

## Header opt-in (guarded, add-only, no layout change)
- engine/CTCBurntEffect.h FABLE_RETAIL_CTCBURNTEFFECT_RESET: `void Reset();`, Ego_r.pdb + FableWin.pdb `?Reset@CTCBurntEffect@@QAEXXZ`,
  landed row 0x007CDD10 (MC2). Declaration only.

## Names
- Leaf: Ego_r.pdb 0x007A97D0 and FableWin.pdb 0x026BC6E0. The locals are FableWin.pdb names (one PDB). `class_name` (the AddTC string) is descriptive.
- NAME_FIXES: none.

## Retail bug
- None found. With a live Z-target the creature loop skips the target's enemies and burns the target and everything not hostile to it
  (`if (PTarget != something && AreThingsEnemies(*PTarget, *something)) continue;`). It reads as intended,
  burning the targeted group, so it is not flagged.

**Coordinator ruling (2026-12-19): lands.** The spelling is the FableWin donor's own text of both inlines (Normalise 0x01ACDFD0, GFFastOneOverSqrt 0x01ACE0A0) through existing C3DVector.h opt-ins with landed precedent; it adds no statement, label, asm or volatile, so it is reconstruction, not a compiler residue. Of the spellings that match, it is the one with direct evidence.

## Landing
- Base commit: see logs/GATED_AT.txt. Gate: logs/land_check.log.
- Queue subject: `land: MCH_WILLENFLAME_1, the enflame spell gets its frame update, 1 row (last missing-code hold, kit MCH_WILLENFLAME_1)`
- Body: `Adds CTCWillEnflame::FrameUpdate 0x007A4660 (Ego_r + FableWin; 2284 bytes). Once the fire ring is released, it plays the cast sound and spawns the level's release effect and rumble. It then burns every willable creature in the radius that is an enemy of the caster (or, when Z-targetting a live target, the target and every creature not hostile to it) with fire damage, a hit event, a burnt effect and the EXPLODING effect, and hits every willable object in range. RELOCATION_MATCH with a passing behaviour test. The hold (one misplaced lea before the object-loop OnHit) is solved by the FableWin donor's text of the vector inlines expanded between the willable test and the setter: Normalise through GFSqr, and the TFloatIntUnion GFFastOneOverSqrt. Both are existing C3DVector.h opt-ins, and the spelling is a fitted scheduling one. The willable test itself is an out-of-line call in retail and both PDB builds, so it was not the lever. engine/CTCBurntEffect.h gains the guarded Reset declaration.`
