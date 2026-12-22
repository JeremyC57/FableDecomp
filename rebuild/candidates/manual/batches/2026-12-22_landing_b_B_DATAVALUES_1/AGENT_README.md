# B_DATAVALUES_1: 27 landed functions get retail's floating point constants

Account B link-first kit (B4; sheet DATA_VALUES_1, list of account A). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_DATAVALUES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 7e725aba0f. Gated at 70cad4153c.

**Problem.** The rows were landed with a constant that differs from the one retail loads. RELOCATION_MATCH masks the address of a pool constant and never compared its value, so the instructions matched and the number was wrong.

**Fix.** Each constant is the value read in Fable.exe at the address that the instruction names. No name, flag or instruction changes.

| Row | Retail | Was | Is | Test edited |
|---|---|---|---|---|
| 0x00427216 CManager::CreateTickSlider | 0042781f [01230788] float 3e124925 | `0.142857f` | `0.142857149f` | yes |
| 0x0056EB48 CSliderAnimator::Update | 0056eb5c [0122DEDC] float 0.0 | `== -1.0f` | `== 0.0f` | yes |
| 0x00657240 CDrawNPCName::IsShowingScreenshotMessage | 00657263 [0123003C] float 25.0 | `10.0f` | `25.0f` | yes |
| 0x00661D70 CThingCreatureBase::IsThingInFrontCone | 00661e41 [0125AAE0] double 0.34906586271325146 | `cos(0.34906585039886590)` | `GFCos(20.0f / 360.0f)` | yes |
| 0x006D72D0 CTCHeroExperience::GetActiveComboMultiplierData | 006d72de [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D7430 CTCHeroExperience::GetNextExperienceFallbackMultiplier | 006d7440 [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D77C0 CTCHeroExperience::AddExperience | 006d77da [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D7DE0 CTCHeroExperience::GetExperienceFallbackMultiplier | 006d7dec [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D7F20 CTCHeroExperience::UpdateComboMultiplier | 006d7f3a 006d7f5c 006d804f [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D80E0 CTCHeroExperience::SetAsHit | 006d80f3 006d8133 [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x006D86D0 CTCHeroExperience::GetOnHitSoundIntensity | 006d86e7 006d8729 [01237F00] double 1.0 | `+ 0.5` | `+ 1.0` | yes |
| 0x007E1FC0 CTCAmbientBird::FrameUpdate | 007e2159 [012700FC] float 41fae147 | `31.36f` | `5.6f * 5.6f` | yes |
| 0x0080C140 CThingFilter_IsEvadeExplosion::IsTravellingAway | 0080c15c [01272318] double 0.43633234594658177 | `cos(0.43633232f)` | `GFCos(25.0f / 360.0f)` | yes |
| 0x0080DC90 CThingFilter_IsEvadeExplosion | no load of its own (calls 0080c140) | `cos((double)0.43633232f)` | `cos(0.43633234594658177)` | yes |
| 0x0082FED0 CThingAICreature::GetMaxRunningSpeed | 0082fedc [0129BA3C] float 1e-4 | `>0.0f` | `>DELTA_NOTIONAL_ZERO` | yes |
| 0x0082FF70 CThingAICreature::GetMaxJoggingSpeed | 0082ff7c [0129BA3C] float 1e-4 | `>0.0f` | `>DELTA_NOTIONAL_ZERO` | yes |
| 0x00830000 CThingAICreature::GetMaxWalkingSpeed | 0083000c [0129BA3C] float 1e-4 | `>0.0f` | `>DELTA_NOTIONAL_ZERO` | yes |
| 0x00875B10 CTools::TestMeshForOccupationAndGetType | 00875da7 [0124F2B8] double 6.2831854820251465 | `6.283185307179586` | `(double)6.2831855f` | yes |
| 0x0087F3A0 CCombatAction_KickThingOnGround::PerformAction | 0087f3e6 [01277D30] float 3d23d70b | `0.04f` | `0.2f * 0.2f` | yes |
| 0x008C6DB0 CCreatureAction_IceTrollIcicleAttack::PerformAction | 008c70be [01281528] double 1.0471975803375246 | `cos(1.0471976f)` | `cos(1.0471975803375246)` | yes |
| 0x00A57F70 CLinearSpline::GetPointWithParam | 00a57fe6 [0129BA3C] float 1e-4 | `target - 1e-5f` | `target - DELTA_NOTIONAL_ZERO` | yes |
| 0x00ADD920 C3DBoundingSphere::AccurateBuildFromPoints | 00addb92 [0129F0B0] double 0.75 | `step *= 0.5` | `step *= 0.75` | yes |
| 0x00C0AAD0 CCombatAbilityDef_00c0aad0::GetElement | 00c0ab13 [0122DEDC] float 0.0 | `return 100.0f` | `return 0.0f` | yes |
| 0x00C599C0 CSalBaseVoice::CalcAzimuthElevation | 00c599ff 00c59a0b 00c59a63 00c59a90 [012B8F70] float 42652ee0 | `57.29578f` | `57.295776f` | yes |
| 0x00C78150 CFloatReverbParameterTranslator::UpdateSize | 00c7815e 00c7816d [012BF1B4] 3f666667; 00c78179 00c78197 [012BF1B0] 3f169696 | `0.9f (2x); 0.5882353f` | `0.90000004f (2x); 0.58823526f` | yes |
| 0x00CFD6C0 CATO_MagicBarrier::Main | 00cfd82c 00cfd85d [0122DEDC] float 0.0 | `-1.0f` | `0.0f` | no |
| 0x00DA4E30 CMagicBarrier::Main | 00da4f9c 00da4fcd [0122DEDC] float 0.0 | `-1.0f` | `0.0f` | no |

**Spelling of the values.**
- 0x00661D70 and 0x0080C140 use GFCos(degrees / 360.0f) of engine/GFCos.h, the form of the other landed cone tests. It folds to retail's doubles bit for bit (3FD6571858203860, 3FDBECDE8101C300).
- 0x008C6DB0 keeps a plain double literal: GFCos(60.0f / 360.0f) gives 1.0471976115464443, another pool entry, not retail's 1.0471975803375246. The original expression is not known.
- 0x007E1FC0 (`5.6f * 5.6f`) and 0x0087F3A0 (`0.2f * 0.2f`): the products are inferred; both give retail's bits, which the rounded decimals did not.
- 0x0082FED0, 0x0082FF70, 0x00830000 and 0x00A57F70 load the named constant DELTA_NOTIONAL_ZERO (0x0129BA3C, 1e-4; name bound at HEAD).

**What it changes in play.** The seven CTCHeroExperience multipliers are whole units plus one, not plus a half. A zero animation step stops the animation in 0x0056EB48 (it was -1). 0x00657240 shows the message below 25 frames, not 10. The other values are corrections in the last digits or of a base case.

**Rows without a listed error.** 0x0080DC90 carries a copy of 0x0080C140 and takes the same value. All others are on the list.
Left for B_DATAVALUES_2: 0x009A25D0 (one constant becomes two) and 0x006D7E10 (also calls a wrong home).

**Proof.** `logs/leafeq.txt`: every leaf equals its HEAD object apart from the constant named in LEAFEQ.tsv. The gate's step 4c compares the constants with retail: 0 BAD VALUE.

**Tests.** `logs/kit_tests.log`. 25 tests are edited to retail's numbers; the new cases fail with the old values. 0x00CFD6C0 and 0x00DA4E30 do not use the number. The funclet row 0x01210E2C includes 0x00C0AAD0; its text is unchanged and its test passes. The same holds for 0x004D33C2, which also includes a source of this kit (`logs/inc_tests.log`). **Moves.** None.

## Landing

- Queue subject: land: B_DATAVALUES_1, 27 landed functions get retail's floating point constants
- Body: 27 rows. Constants that RELOCATION_MATCH never compared now have the value that Fable.exe holds; 25 tests follow retail's numbers.
