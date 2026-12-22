# B_STRONG_21: 17 rows drop row-local copies and stand-ins of nine shared functions, mostly GetSubDef<T>

Account B link-first kit (B6), strong copies, wave 2: nine groups, no header edit. Built at 96fc459b30. Gated at c53b176674. Needs B_STRONG_HDR_1 (landed).

**Problem.** These callers reach their callee under a made-up name, or carry their own strong copy of a template function that has a landed row (its home row). A link then
leaves the name open or keeps the wrong copy, and never uses the home row.

**Fix.** Each row includes the shared headers and calls the shared function under the home's own name. Each group stands alone.

| Home | Name | Rows edited |
|---|---|---|
| 0x007E1D30 | CDefClassBase::GetSubDef<CBonusItemDef> | 0x007E1EB0 0x007ED870 0x007EDBE0 0x007EDD60 0x00847BE0 |
| 0x0074F7D0 | GetSubDef<CChestDef> | 0x00750050 0x00750540 |
| 0x007B5680 | GetSubDef<CActivateQuestDef> | 0x007EF600 |
| 0x005936C2 | GetSubDef<CAbilityDef> | 0x007F4D50 |
| 0x00580034 | GetSubDef<CHeroDef> | 0x0057ADB8 |
| 0x007BE7EA (edited: strong to pick-any) | GetSubDef<CThingMultiArrowShotDef> | 0x007BD2A7 0x007BDD77 |
| 0x00A6B620 (edited: renamed, strong to pick-any) | vector<pair<unsigned long, unsigned long> >::vector(unsigned int) | 0x00A6AAA0 |
| 0x007F1EE0 | GetSubDef<CRumbleDef> | 0x007F1B70 |
| 0x00403FF0 | CPersistTraits<bool>::TransferIn | 0x00580194 |

0x007ED870 also gets right names for 0x005D8E50 CTCInventoryItem::ReturnToInventory, 0x006644F0 CThingCreatureBase::SetCurrentAction and 0x007ED780, the
CCreatureAction_ShowItemToThing constructor. 0x00A6AAA0 calls 0x00A6C080 as std::sort. 0x007F1B70 loses its made-up namespace NFactory007f1b70.

**Selves that change** (`RENAMED.tsv`).
- 0x007E1EB0 vfunc_28 becomes CTCCarriedActionUseRead::OnActionUse(CThing&), virtual: Ego_r 0x007DDA70, FableWin 0x02788E90; vtable slot 28, as its landed siblings 0x007ED870, 0x007EDBE0 and 0x007EDD60.
- 0x0057ADB8 becomes CTCHeroStats::ResetTrainingStatus (Ego_r 0x0056DF70, FableWin 0x01E697C3); the made-up class CTCHeroStats_Retail goes from this row only as a side effect. Its callers 0x0057D1A4 and
  0x00899680 already bind the new name.
- 0x007BD2A7 becomes NThingShot::CTCShotDefinitionMultiArrow::GetWeaponTrailGraphic, virtual (Ego_r 0x007BC479, FableWin 0x02709DC1). No landed row binds the old name.
- 0x00A6AAA0 becomes CTextureManager::Initialise(const CArray<CTextureManagerPoolInfo>&) (Ego_r 0x00B7E070, FableWin 0x03186960). Its caller 0x00B3CB30 already binds it so.
- 0x00A6B620 becomes the STLport 4.6 size constructor of vector<pair<unsigned long, unsigned long> >. The constructor is in no PDB; its only caller sorts the same array with the landed
  std::sort<pair<unsigned long, unsigned long>*> at 0x00A6C080.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt callee names (LEAFEQ.tsv).
- 0x00847BE0 and 0x007BDD77 change no name in the graded function: they called the right name but carried their own strong body for it, with other bytes in 0x00847BE0 (153 v 182). 0x007BE7EA only changes its selection. The stock builder reverts a row without a rename, so the kit was built with a private copy of respell_batch.py that lets these three through the same
  leaf-equality and pick-any checks (as in B_STRONG_20). The gate is the shared one, unchanged.
- Copies: each pick-any copy in the ported objects that has a landed home was compared with that home compiled at HEAD: all IDENTICAL (`logs/HOMECMP.txt`). That includes
  SetDynamicCast<const CDefClassBase> of CDefPointer<const CBonusItemDef> against the landed 0x00592EE3.
- The landed rows outside the kit that use a home's name and carry a copy of it hold IDENTICAL pick-any copies.
- 0x007BE7EA: its specialization becomes `inline`, kept by an address in this file, so it no longer clashes with the copies its callers emit. 0x00A6B620 is an explicit instantiation of the shared template.

**Differing copies.** 0x007BDD77 keeps five and 0x00580194 one (0x004115A0). HEAD's objects have the same ones; HEAD's 0x007BDD77 also had 0x0040DCE0 and HEAD's 0x00580194 also had a strong 0x00403FF0, and
both are gone.

**Census.** The residual census cache had no entry for some landed rows this kit does not touch. The repo tool `link_first/coordinator/census/drv.py` was run for them, into a private copy of the cache: 0x004A89D0 0x0057A545 0x00592495 0x007727E0 0x007811D0 0x00781200 0x007E3930.

**Left.**
- 0x007504E0 has the made-up self SetInterface9Flag@CThingOwner_007504e0; 0x00750540 goes on calling it as CTCChest::SetPushableByHero.
- 0x007DF380 (~CCreatureAction_UseWallMount) and 0x00629060 (~CCreatureAction_ActivateQuest) have made-up selves. 0x007EDBE0 and 0x007EF600 emit pick-any copies of those destructors under the right names.
- Landed 0x006C9490 and 0x008315C0 hold a differing copy of 0x00403FF0 (472 v 521 bytes), as at HEAD.
- 0x008CB940 (GetSubDef<CSummonerDef>) and 0x007AE3D0 (CPersistTraits<bool>::TransferIn) were in this kit and came out at the step 6b pre-check. Both grade RELOCATION_MATCH only with a visible body of a function
  they call, which turns their own strong copy of it into a pick-any one. For 0x00669D30 CSpecialEffectsDef::GetEffectFromString, 29 other landed rows still hold a strong copy; for 0x00403FF0, 0x006C9490 and 0x008315C0 call a
  differing copy. Declared only, both rows differ (580 and 1,104 bytes, same length). They follow once those copies are gone.
- 0x007ED560 and others still use the old spellings of 0x005D8E50 and 0x006644F0, so those table lines stay.

**Moves.** EXPECTED_MOVES.tsv (16).

## Landing
- Queue subject: `land: 17 rows call GetSubDef<T>, the bool reader and the pair vector constructor through the shared headers, 5 rows get their real names, 16 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_STRONG_21): nine groups of callers drop made-up callee names or their own template bodies for the shared headers. 0x007BE7EA and 0x00A6B620 turn pick-any. Leaves unchanged (RELOCATION_MATCH), no header edit. Built at 96fc459b30.`
