# MC2_FP_1: CTCForcePushPower::FrameUpdate 0x007A56B0

Gated KIT_MC2_FP_1_GATES_PASS on origin/FullDecomp 1447ab6493 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- header equivalence: 27 landed includers of the two replaced headers, 1 differs (the kit row only);
- pk_all EQ 26, NOADDR 163, NEQ 0; PK_DEBT 3 copies object-identical to the landed emitters (0x0097F3A0 x2, 0x00795300); no-home copies
  0 stopping (the bound rough-area copy graded EQ, 162 listed unreached);
- vtgate2 1/1 OK; 0 LNK2005; moves 1, expected 1 (007a56b0 - -> agree_pdb);
- header policy 0 gained warnings, 7 notes (the two local classes in the row, the test's models).

## The row
- 0x007A56B0 ?FrameUpdate@CTCForcePushPower@@UAEXXZ, 1998 B, RELOCATION_MATCH at default flags, test PASS. Ego_r.pdb 0x007AA7A0 +
  FableWin.pdb 0x026BF090; the CTCBase::FrameUpdate override. Not in the manifest before: BOUNDS line added.
- Body from the FableWin donor (statement order, callee names): the cast-delay countdown and RemoveTC(TCI_FORCE_PUSH_POWER); the wind-blown
  dust effect from the strongest engine theme's material when the caster is not inside a containing volume; the LEVEL_n effect pair by
  spell level; the level effects and GENERIC_DUST_EFFECT when standing on a thing; PlayCastSound and MakeNoise; the rough-area scan with
  In3DRange + CanBeHitByEpicSpell; per thing the force-pushable / targetable / alive / enemy filters, the special-ability hit event, then
  either SetUpForcePush on a creature (type flag 8, mode 0xD inactive; CTCForcePushed added when missing) or a radius-scaled hit on a
  damageable object (ObjectDamage[level], or the parent def's CSpecialAbilitiesForcePushDataDef Damage, attribute 8, guaranteed unless
  mode 0xD is active). Every callee is a landed row.
- Lever (Inline-budget line 2 of the source): visible out-of-line bodies for CDefClassBase::GetSubDef (the generic body of
  CDefClassBase_GetSubDef.h), CSpecialEffectsDef::GetEffectFromString (FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY),
  the rough-area scan (FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA) and the 9-argument CHitParameters owner body
  (FABLE_RETAIL_FLASH_HIT_CTOR_OWNER_PASS30), all existing opt-ins. With declaration-only callees VC7.1 treats the locals whose addresses
  they take as escaped and the frame grows past retail's 0x134.
- CSpecialAbilitiesForcePushDataDef (RTTI .?AVCSpecialAbilitiesForcePushDataDef@@, a CSubDefClassBase, Damage +0x28) and
  CTCForcePushPower have no shared header; both are local classes in the row (HDR_GATE note).

## Header opt-ins (guarded, add-only, no layout change)
- engine/CMaterialDef.h FABLE_RETAIL_CMATERIALDEF_GETRANDOMWINDBLOWINGDUSTEFFECT: `long GetRandomWindBlowingDustEffect() const;`
  (Ego_r + FableWin `?GetRandomWindBlowingDustEffect@CMaterialDef@@QBEJXZ`, landed row 0x008EE6C0).
- engine/CTCWillResponse.h FABLE_RETAIL_CTCWILLRESPONSE_FORCEPUSHABLE: `static bool FABLE_FASTCALL IsThingForcePushable(const CThing*);`
  (Ego_r + FableWin `?IsThingForcePushable@CTCWillResponse@@SI_NPBVCThing@@@Z`, landed row 0x007E4430).

## Tables
- TABLE_CHANGES adds two reloc bindings for template copies this row reaches with no home: GetAllThingsInRoughArea<CThingPhysical, ...,
  CFilter_Bind2<In3DRange, CanBeHitByEpicSpell> > -> 0x007A63D0 and GetSubDef<CSpecialAbilitiesForcePushDataDef> -> 0x007A61D0, both
  landed rows and both retail callees of 0x007A56B0; with the bindings pk grades both copies EQ.
- PK_DEBT (EXTRA_RULES 2026-11-24): CDefPointer<CDefClassBase>::Release / ~CDefPointer (emitter 0x0097F3A0, as the MC1 0x009056F0 kit)
  and CThing::GetTC<CTCVolumeContainmentTracker> (emitter 0x00795300); unreached NEQ copies, comdat_cmp IDENTICAL to the emitter's.

## Landing
- Queue subject: `land: MC2_FP_1, the force-push spell's per-frame update gets its body, 1 row (missing-code kit MC2_FP_1)`
- Body: `Adds CTCForcePushPower::FrameUpdate 0x007A56B0 (Ego_r + FableWin): the cast-delay countdown, the level and dust effects, and the push or radius-scaled hit on every hittable thing in range, RELOCATION_MATCH with a passing test. Two guarded add-only header declarations of landed rows and two reloc bindings for template copies the row reaches.`
