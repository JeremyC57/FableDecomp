# MC2_WL_1: CTCWillLightning::FrameUpdate 0x007A2640 (+ the 0x0079FD90 self respell)

Gated KIT_MC2_WL_1_GATES_PASS on origin/FullDecomp 2b3a05de07 (logs/land_check.log). Results:
- regrade 2/2 (the new row and the respelt owner 0x0079FD90), strict headers + strict leaf;
- header equivalence: 104 landed includers of the four replaced headers preprocess identically (the two plain FABLE_STATIC_ASSERTs below
  an insertion are pinned at their old lines, FABLE_STATIC_ASSERT_AT(67 / 29));
- pk_all EQ 19, NOADDR 87, NEQ 0; no-home copies 0 stopping (0x004D6915 and 0x004A9710 booked and graded EQ, 74 listed unreached);
- vtgate2 1/1 OK; 0 LNK2005 (row link and owner link);
- moves 2, expected 2 (007a2640 - -> agree_pdb; 0079fd90 agree_unverified -> agree_pdb).

## The row
- 0x007A2640 ?FrameUpdate@CTCWillLightning@@UAEXXZ, 1636 B (the 5-entry state jump table 0x007A2C90 included), RELOCATION_MATCH at default
  flags, test PASS. Ego_r.pdb 0x007A7F60 + FableWin.pdb 0x026B66D0; slot 9 of the CTCWillLightning vtable 0x0126C724 (ptr 0x0126C748).
  Not in the manifest before: BOUNDS line added.
- Body from the FableWin donor (statement order, callee names): beam validity loop, InitialiseBeams, the AI hold-down countdown, the
  will-button timer, the clock, Deactivate on a dead caster / a released button, StartHandEffects, the state switch (ACTIVATING / ACTIVE
  build-up actions and facing the target override, the DEACTIVATING release action with the removed item, the DEAD clean-up: ability mutex
  unlocked, TCI_WILL_LIGHTNING removed), then the combat timer, the stamina charge, MakeNoise, the random main beams and the beam updates.
- No lever, no Inline-budget line. Shape notes in the source header: a one-case switch on the button state; a scoped named CCharString
  for the noise; STLport's distance-form list::size (FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE); the stamina quotient without FableWin's `* 1.0`.
- pk: the CIntelligentPointer<CThingCreatureBase> vtable this TU emits (the by-value player copy) reaches the scalar deleting destructor
  0x004D6915; FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 (the existing size-built owner opt-in, used by eight landed rows) makes
  that copy grade EQ.

## Header opt-ins (guarded, add-only, no layout change)
- engine/CTCWillLightning.h FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE: in the _CLASS branch, m_tTimer typed as its Ego_r.pdb
  CWillButtonHelperTimer (same 0x34 bytes at +0x2c; the generated branch's _AICASTING opt-in already does this); the declarations of
  FrameUpdate (virtual), StopLoopingSound, and the private InitialiseBeams / StartHandEffects / Deactivate / AllBeamsInactive /
  MakeRandomBeam; the inline private ChangeState / IsInactive (FableWin-only, bodies from FableWin 0x026B66A0 / 0x026B7A60);
  CLightningBeam::IsTargetValid() const.
- engine/CWillButtonHelperTimer.h FABLE_RETAIL_CWILLBUTTONHELPERTIMER_AI_INLINE: inline SetAIHoldingDown / QIsAICasting (FableWin-only
  0x026B7520 / 0x026B7540; retail tests and stores the flags in place).
- engine/CCreatureAction_BuildUpWillLightningSpell.h FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VM_CTOR: the constructor in
  the landed row's spelling (see NAME_FIXES).
- engine/CTCTargetingAI.h FABLE_RETAIL_CTCTARGETINGAI_GETSCRIPTTARGETOVERRIDE: the inline const accessor (FableWin 0x026B2CE0) for the
  respelt IsTargetValid.

## Respell folded in (spelling only, bytes unchanged)
- 0x0079FD90 was landed as `?IsTargetValid@CLightningBeam@@QAE_NXZ` on a file-local CLightningBeam / CTCOwned stand-in. Ego_r.pdb 0x007A5270
  and FableWin.pdb 0x026B29F0 spell `?IsTargetValid@CLightningBeam@CTCWillLightning@@QBE_NXZ` (nested class, const), which FrameUpdate
  calls. The row is retyped onto the shared engine/CTCWillLightning.h beam, CTCTargetingBase (GetPTargetedThing) and CTCTargetingAI
  (GetScriptTargetOverride), as the FableWin donor spells it; it stays RELOCATION_MATCH 253 B, pk clean. OWNERS.tsv replaces its
  self_symbols line, RENAMED.tsv records the old spelling, and its standalone test's structs are renamed BeamModel / TargetingModel so no
  source outside the kit keeps the old symbol. No other landed source names it. (Like the folded 0x00B10220 respell: class scope and a
  qualifier change, not a parameter or kind change.)

## NAME_FIXES (left for the link-first track)
- 0x008BCB80: the landed ctor is `..@@QAE@PAVCThingCreatureBase@@@Z`; Ego_r.pdb 0x008F51B0 + FableWin.pdb 0x02A1EB60 take the creature by
  reference (`AAV`). A parameter-type respell of a self row, so FrameUpdate calls the landed spelling (links today); respell the VM_CTOR
  declaration with that row.

## Landing
- Queue subject: `land: MC2_WL_1, the will-lightning spell's per-frame update gets its body, 2 rows (missing-code kit MC2_WL_1)`
- Body: `Adds CTCWillLightning::FrameUpdate 0x007A2640 (Ego_r + FableWin): beam validation, the will-button timer, the activate / deactivate state machine with the creature build-up and release actions, stamina cost and beam updates, RELOCATION_MATCH with a passing test. Respells the landed CLightningBeam::IsTargetValid 0x0079FD90 to its PDB spelling (nested, const) on the shared headers so the new caller binds it; bytes unchanged.`
