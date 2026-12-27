# C_PERSTAB_1: the persist context writes its component and vector tables under their own class names, 56 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

56 rows. 29 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PERSTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0047CF3F | `void CPersistTraits<C3DVector>::TransferBinaryIn(CMemoryDataInputStream *, C3DVector *)` | `void CPersistTraits<C3DVector>::TransferBinaryIn(CMemoryDataInputStream &, C3DVector &)` | FableWin.pdb, Ego_d.pdb |
| 0x004AA360 | `void CPersistTraits<double>::TransferBinaryIn(CMemoryDataInputStreamReader *, double *)...` | `void CPersistTraits<double>::TransferBinaryIn(CMemoryDataInputStream &, double &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004B8680 | `void CPersistContext_TransferableComponent<ENumAcceptedBoasts>::TransferOut(CPersistCon...` | `void CPersistContext_TransferableComponent<int>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0057F95E | `void CPersistContext_TransferableComponent_TransferOut(CPersistContext_TransferableComp...` | `void CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006859B0 | `void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferOut(CPersi...` | `void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006859F0 | `void CPersistTraits<COpinionTransientOffset>::TransferOut(CPersistContext *, CCharStrin...` | `void CPersistTraits<COpinionTransientOffset>::TransferOut(CPersistContext &, CCharString &, COpinionTransientOffset const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00686200 | `void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersis...` | `void CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersistContext &, CStringParser &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00686240 | `void CPersistTraits<CAppearanceModifierGraphics::CEntry>::TransferIn(CPersistContext *,...` | `void CPersistTraits<COpinionTransientOffset>::TransferIn(CPersistContext &, CStringParser &, COpinionTransientOffset &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006BACE0 | `void CPersistContext_TransferableComponent<CFaction>::TransferIn(CPersistContext &, CSt...` | `void CPersistContext_TransferableComponent<CFaction>::TransferIn(CPersistContext &, CStringParser &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006BAD20 | `void CPersistContext_TransferableComponent<CFaction>::TransferOut(CPersistContext &, CC...` | `void CPersistContext_TransferableComponent<CFaction>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0074DDB0 | `EWeaponClass * vec_Umove(vec *, void *, EWeaponClass *)` | `void CPersistContext_TransferableVector<CDefIndex>::Resize(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007AD7D0 | `void CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersist...` | `void CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00800400 | `void CPersistContext_TransferableComponent<C2DVector>::TransferIn(CPersistContext &, CS...` | `void CPersistContext_TransferableComponent<C2DVector>::TransferIn(CPersistContext &, CStringParser &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00800430 | `void CPersistContext_TransferableComponent<C2DVector>::TransferOut(CPersistContext &, C...` | `void CPersistContext_TransferableComponent<C2DVector>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009E7F00 | `void CPersistTraits<C2DVector>::TransferOut(CPersistContext *, CCharString *, C2DVector *)` | `void CPersistTraits<C2DVector>::TransferOut(CPersistContext &, CCharString &, C2DVector &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00CDCB50 | `void TransferBinaryIn_00cdcb50(CMemoryDataInputStream *, long *)` | `void CPersistTraits<EGameflowPosition>::TransferBinaryIn(CMemoryDataInputStream &, EGameflowPosition &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00CDCEB0 | `void TransferBinaryIn_00cdceb0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<EPlaceInHeroSouls>::TransferBinaryIn(CMemoryDataInputStream &, EPlaceInHeroSouls &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00CDCF60 | `void CTransferableLong_009e2560::TransferOut(CPersistContext *, long)` | `void CPersistContext_TransferableComponent<EPlaceInHeroSouls>::TransferOut(CPersistContext &, CCharString &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E257C0 | `void CPersistContext::Transfer<EOrchardFarmTraderEscortPhase>(char const *, EOrchardFar...` | `void CPersistContext::Transfer<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>(char const *, NScript::CQR_EscortTrader_ManagerScript::EscortTraderMa...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E258A0 | `void TransferBinaryIn_00e258a0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CQR_EscortTrader_ManagerScr...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E75840 | `void CPersistContext::Transfer<EStageNumber>(char const *, EStageNumber &, EStageNumber...` | `void CPersistContext::Transfer<NScript::CV_ExposeMayorScript::STAGE_IN_PATH>(char const *, NScript::CV_ExposeMayorScript::STAGE_IN_PATH &, NScript::CV_ExposeMayorScrip...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E75920 | `void TransferBinaryIn_00e75920(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CV_ExposeMayorScript::STAGE_IN_PATH>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CV_ExposeMayorScript::STAGE_IN_PATH &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E759F0 | `void CPersistContext::Transfer<EPath>(char const *, EPath &, EPath const &)` | `void CPersistContext::Transfer<NScript::CV_ExposeMayorScript::PATH_ID>(char const *, NScript::CV_ExposeMayorScript::PATH_ID &, NScript::CV_ExposeMayorScript::PATH_ID c...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00E75AD0 | `void TransferBinaryIn_00e75ad0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CV_ExposeMayorScript::PATH_ID>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CV_ExposeMayorScript::PATH_ID &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00EB65A0 | `void CPersistContext::Transfer<ESheriffState>(char const *, ESheriffState &, ESheriffSt...` | `void CPersistContext::Transfer<NScript::CV_MurderTwistFinalScript::ESheriffState>(char const *, NScript::CV_MurderTwistFinalScript::ESheriffState &, NScript::CV_Murder...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00EB6680 | `void TransferBinaryIn_00eb6680(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CV_MurderTwistFinalScript::ESheriffState>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CV_MurderTwistFinalScript::ESheriffState &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00EB6750 | `void CPersistContext::Transfer<EAssassinState>(char const *, EAssassinState &, EAssassi...` | `void CPersistContext::Transfer<NScript::CV_MurderTwistFinalScript::EAssassinState>(char const *, NScript::CV_MurderTwistFinalScript::EAssassinState &, NScript::CV_Murd...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00EB6830 | `void TransferBinaryIn_00eb6830(CMemoryDataInputStream *, long *)` | `void CPersistTraits<NScript::CV_MurderTwistFinalScript::EAssassinState>::TransferBinaryIn(CMemoryDataInputStream &, NScript::CV_MurderTwistFinalScript::EAssassinState &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F2D5B0 | `void TransferBinaryIn_00f2d5b0(CMemoryDataInputStream *, long *)` | `void CPersistTraits<EFeatAttackType>::TransferBinaryIn(CMemoryDataInputStream &, EFeatAttackType &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004E8A87 | `void std::vector<CDefIndex>::resize(unsigned int, CDefIndex const &)` | 0x0074DDB0 |
| 0x00995030 | `C2DVector CDataInputStream::Read2DVector(void)` | 0x00800B90 |
| 0x012E1DA4 | `const CPersistContext_TransferableComponent<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>::`vfta...` | 0x00E257C0 |
| 0x012E9764 | `const CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::STAGE_IN_PATH>::`vftable'` | 0x00E75840 |
| 0x012E976C | `const CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::PATH_ID>::`vftable'` | 0x00E759F0 |
| 0x012F0474 | `const CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::ESheriffState>::`vftable'` | 0x00EB65A0 |
| 0x012F047C | `const CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::EAssassinState>::`vftable'` | 0x00EB6750 |

**Not a plain rename.** The rows of `CPersistContext::Transfer` had a local copy of the component class, and the tables stood under names that several tables shared. Four functions had the name of another type. A call through a missing slot would read the bytes behind the table. The kit has 56 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D644 | `CPersistContext_TransferableComponentGenericType` | 2 | 1, 2 | 0, 1 | 2 | 0 | 26 rows |
| 0x0122DEE8 | `CPersistContext_TransferableVectorGenericType` | 4 | 1, 4 | 0, 1 | 4 | 0 | 0x0074DE50 0x00CDCF80 |
| 0x0122DEFC | `CPersistContext_TransferableComponent<CCharString>` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x004109A0 0x004B05C0 0x00B0D360 0x00B1A870 |
| 0x0122DF2C | `CPersistContext_TransferableComponent<CWideString>` | 2 | 1 | 1 | 2 | 0 | 0x00410AC0 |
| 0x0122DF38 | `CPersistContext_TransferableComponent<long>` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x00410BE0 0x004B05C0 0x00B0D360 0x00B1A870 |
| 0x01236750 | `CPersistContext_TransferableComponent<C3DVector>` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x004859AD 0x00B0D360 0x00B1A870 |
| 0x01238C80 | `CPersistContext_TransferableComponent<double>` | 2 | 1 | 1 | 2 | 0 | 0x004AB710 |
| 0x01239378 | `CPersistContext_TransferableComponent<int>` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x004B05C0 0x004B8D70 |
| 0x01239A74 | `CPersistContext_TransferableComponent<short>` | 2 | 1 | 1 | 2 | 0 | 0x004CC3F0 |
| 0x0124F2F4 | `CPersistContext_TransferableComponent<EHeroTrainingStatus>` | 2 | 1 | 1 | 2 | 0 | 0x00580371 |
| 0x01253F18 | `CPersistContext_TransferableComponent<CDefIndex>` | 2 | 1 | 1 | 2 | 0 | 0x005CC1E8 |
| 0x0125A188 | `CPersistContext_TransferableComponent<CRGBColour>` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x006420F0 0x00B1A870 |
| 0x0125BAB0 | `CPersistContext_TransferableComponent<COpinionTransientOffset>` | 2 | 1 | 1 | 2 | 0 | 0x00685F80 |
| 0x0125D560 | `CPersistContext_TransferableComponent<CFaction>` | 2 | 1 | 1 | 2 | 0 | 0x006BABD0 |
| 0x01268AF0 | `CPersistContext_TransferableVector<CDefIndex>` | 4 | 1 | 1 | 4 | 0 | 0x0074DE50 |
| 0x0126D3AC | `CPersistContext_TransferableComponent<EScriptingStateGroups>` | 2 | 1 | 1 | 2 | 0 | 0x007AD6D0 |
| 0x0126D7EC | `CPersistContext_TransferableComponent<ECrimeSeverity>` | 2 | 1 | 1 | 2 | 0 | 0x007B45A0 |
| 0x01272208 | `CPersistContext_TransferableComponent<C2DVector>` | 2 | 1 | 1 | 2 | 0 | 0x00800B90 |
| 0x012C2EC4 | `CPersistContext_TransferableComponent<EGameflowPosition>` | 2 | 1 | 1 | 2 | 0 | 0x00CDCA70 |
| 0x012C2ED4 | `CPersistContext_TransferableComponent<EPlaceInHeroSouls>` | 2 | 1 | 1 | 2 | 0 | 0x00CDCDD0 |
| 0x012C2EDC | `CPersistContext_TransferableVector<bool>` | 4 | 4 | 4 | 4 | 0 | 0x00CDCF80 |
| 0x012E1DA4 | `CPersistContext_TransferableComponent<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>` | 2 | - | - | 2 | 0 | 0x00E257C0 |
| 0x012E9764 | `CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::STAGE_IN_PATH>` | 2 | - | - | 2 | 0 | 0x00E75840 |
| 0x012E976C | `CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::PATH_ID>` | 2 | - | - | 2 | 0 | 0x00E759F0 |
| 0x012F0474 | `CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::ESheriffState>` | 2 | - | - | 2 | 0 | 0x00EB65A0 |
| 0x012F047C | `CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::EAssassinState>` | 2 | - | - | 2 | 0 | 0x00EB6750 |
| 0x012FB898 | `CPersistContext_TransferableComponent<EFeatAttackType>` | 2 | 1 | 1 | 2 | 0 | 0x00F2D4D0 |

Five of these 27 tables belong to the quest scripts. They have two slots now, both right. At HEAD each had one, which was wrong, under the name of a global enum that no PDB has:

| Table | Row | Class at HEAD | Class now |
|---|---|---|---|
| 0x012E1DA4 | 0x00E257C0 | `CPersistContext_TransferableComponent<EOrchardFarmTraderEscortPhase>` | `CPersistContext_TransferableComponent<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>` |
| 0x012E9764 | 0x00E75840 | `CPersistContext_TransferableComponent<EStageNumber>` | `CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::STAGE_IN_PATH>` |
| 0x012E976C | 0x00E759F0 | `CPersistContext_TransferableComponent<EPath>` | `CPersistContext_TransferableComponent<NScript::CV_ExposeMayorScript::PATH_ID>` |
| 0x012F0474 | 0x00EB65A0 | `CPersistContext_TransferableComponent<ESheriffState>` | `CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::ESheriffState>` |
| 0x012F047C | 0x00EB6750 | `CPersistContext_TransferableComponent<EAssassinState>` | `CPersistContext_TransferableComponent<NScript::CV_MurderTwistFinalScript::EAssassinState>` |

**Renamed homes.** 29 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00CDCB50 | `?TransferBinaryIn_00cdcb50@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4EGameflowPosition@@@@QAEXAAVCMemoryDataInputStream@@AAW4EGameflowPosition@@@Z` |
| 0x00CDCEB0 | `?TransferBinaryIn_00cdceb0@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4EPlaceInHeroSouls@@@@QAEXAAVCMemoryDataInputStream@@AAW4EPlaceInHeroSouls@@@Z` |
| 0x00E257C0 | `??$Transfer@W4EOrchardFarmTraderEscortPhase@@@CPersistContext@@QAEXPBDAAW4EOrchardFarmTraderEscortPhase@@ABW41@@Z` | `??$Transfer@W4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@CPersistContext@@QAEXPBDAAW4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@ABW4123@@Z` |
| 0x00E258A0 | `?TransferBinaryIn_00e258a0@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@Z` |
| 0x00E75840 | `??$Transfer@W4EStageNumber@@@CPersistContext@@QAEXPBDAAW4EStageNumber@@ABW41@@Z` | `??$Transfer@W4STAGE_IN_PATH@CV_ExposeMayorScript@NScript@@@CPersistContext@@QAEXPBDAAW4STAGE_IN_PATH@CV_ExposeMayorScript@NScript@@ABW4123@@Z` |
| 0x00E75920 | `?TransferBinaryIn_00e75920@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4STAGE_IN_PATH@CV_ExposeMayorScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4STAGE_IN_PATH@CV_ExposeMayorScript@NScript@@@Z` |
| 0x00E759F0 | `??$Transfer@W4EPath@@@CPersistContext@@QAEXPBDAAW4EPath@@ABW41@@Z` | `??$Transfer@W4PATH_ID@CV_ExposeMayorScript@NScript@@@CPersistContext@@QAEXPBDAAW4PATH_ID@CV_ExposeMayorScript@NScript@@ABW4123@@Z` |
| 0x00E75AD0 | `?TransferBinaryIn_00e75ad0@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4PATH_ID@CV_ExposeMayorScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4PATH_ID@CV_ExposeMayorScript@NScript@@@Z` |
| 0x00EB65A0 | `??$Transfer@W4ESheriffState@@@CPersistContext@@QAEXPBDAAW4ESheriffState@@ABW41@@Z` | `??$Transfer@W4ESheriffState@CV_MurderTwistFinalScript@NScript@@@CPersistContext@@QAEXPBDAAW4ESheriffState@CV_MurderTwistFinalScript@NScript@@ABW4123@@Z` |
| 0x00EB6680 | `?TransferBinaryIn_00eb6680@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4ESheriffState@CV_MurderTwistFinalScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4ESheriffState@CV_MurderTwistFinalScript@NScript@@@Z` |
| 0x00EB6750 | `??$Transfer@W4EAssassinState@@@CPersistContext@@QAEXPBDAAW4EAssassinState@@ABW41@@Z` | `??$Transfer@W4EAssassinState@CV_MurderTwistFinalScript@NScript@@@CPersistContext@@QAEXPBDAAW4EAssassinState@CV_MurderTwistFinalScript@NScript@@ABW4123@@Z` |
| 0x00EB6830 | `?TransferBinaryIn_00eb6830@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4EAssassinState@CV_MurderTwistFinalScript@NScript@@@@QAEXAAVCMemoryDataInputStream@@AAW4EAssassinState@CV_MurderTwistFinalScript@NScript@@@Z` |
| 0x00F2D5B0 | `?TransferBinaryIn_00f2d5b0@@YGXPAVCMemoryDataInputStream@@PAJ@Z` | `?TransferBinaryIn@?$CPersistTraits@W4EFeatAttackType@@@@QAEXAAVCMemoryDataInputStream@@AAW4EFeatAttackType@@@Z` |
| 0x004B8680 | `?TransferOut@?$CPersistContext_TransferableComponent@W4ENumAcceptedBoasts@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@H@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x0057F95E | `?CPersistContext_TransferableComponent_TransferOut@@YIXPAUCPersistContext_TransferableComponent@@HPAVCPersistContext@@PAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x007AD7D0 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x00CDCF60 | `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@W4EPlaceInHeroSouls@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x006859B0 | `?TransferOut@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x00686200 | `?TransferIn@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` |
| 0x006BAD20 | `?TransferOut@?$CPersistContext_TransferableComponent@VCFaction@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x006BACE0 | `?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` |
| 0x00800430 | `?TransferOut@?$CPersistContext_TransferableComponent@VC2DVector@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` |
| 0x00800400 | `?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` |
| 0x006859F0 | `?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXPAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z` | `?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z` |
| 0x00686240 | `?TransferIn@?$CPersistTraits@UCEntry@CAppearanceModifierGraphics@@@@QAEXPAVCPersistContext@@PAVCStringParser@@PAUCEntry@CAppearanceModifierGraphics@@@Z` | `?TransferIn@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCOpinionTransientOffset@@@Z` |
| 0x009E7F00 | `?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXPAVCPersistContext@@PAVCCharString@@PAVC2DVector@@@Z` | `?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVC2DVector@@@Z` |
| 0x0074DDB0 | `?vec_Umove@@YIPAUEWeaponClass@@PAUvec@@PAXPAU1@@Z` | `?Resize@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEXJ@Z` |
| 0x0047CF3F | `?TransferBinaryIn@?$CPersistTraits@VC3DVector@@@@QAEXPAVCMemoryDataInputStream@@PAVC3DVector@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VC3DVector@@@@QAEXAAVCMemoryDataInputStream@@AAVC3DVector@@@Z` |
| 0x004AA360 | `?TransferBinaryIn@?$CPersistTraits@N@@QBEXPAUCMemoryDataInputStreamReader@@PAN@Z` | `?TransferBinaryIn@?$CPersistTraits@N@@QAEXAAVCMemoryDataInputStream@@AAN@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004109A0 | CCharString CDataInputStream CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00410AC0 | CDataInputStream CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits CWideString | none |
| 0x00410BE0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x0047CF3F | CDataInputStream CMemoryDataInputStream CPersistTraits | none |
| 0x004859AD | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x004AA360 | CDataInputStream CMemoryDataInputStreamReader CPersistTraits | none |
| 0x004AB710 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x004B8680 | CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x004B8D70 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x004CC3F0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x0057F95E | CPersistContext_TransferableComponent | none |
| 0x00580371 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x005CC1E8 | CDataOutputStream CDefIndex CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x006420F0 | CDataInputStream CDataOutputStream CMemoryDataInputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CRGBColour | none |
| 0x006859B0 | COpinionTransientOffset CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | CPersistTraits |
| 0x006859F0 | COpinionTransientOffset | CCharString CPersistTraits |
| 0x00685F80 | CDataOutputStream COpinionTransientOffset CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | none |
| 0x00686200 | COpinionTransientOffset CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | CPersistTraits |
| 0x00686240 | CAppearanceModifierGraphics CEntry | CBasicString CCharString CStringParser |
| 0x006BABD0 | CCharString CCharStringSet CFaction CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | none |
| 0x006BACE0 | CCharString CFaction CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType set | CPersistTraits |
| 0x006BAD20 | CCharString CFaction CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType set | CPersistTraits |
| 0x0074DDB0 | EWBlock EWeaponClass vec | none |
| 0x0074DE50 | CPersistContext CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType | none |
| 0x007AD6D0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x007AD7D0 | CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x007B45A0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00800400 | C2DVector CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | CPersistTraits |
| 0x00800430 | C2DVector CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | CPersistTraits |
| 0x00800B90 | C2DVector CDataOutputStream CMemoryDataInputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType | none |
| 0x009E7F00 | C2DVector | CCharString CPersistTraits |
| 0x00CDCA70 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00CDCDD0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00CDCF60 | CTransferableLong_009e2560 | none |
| 0x00CDCF80 | CPersistContext CPersistContext_TransferableVector CPersistContext_TransferableVectorGenericType allocator vector | none |
| 0x00E257C0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00E75840 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00E759F0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00EB65A0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00EB6750 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |
| 0x00F2D4D0 | CDataOutputStream CPersistContext CPersistContext_TransferableComponent CPersistContext_TransferableComponentGenericType CPersistTraits | none |

**New headers** (one class each):

- engine/ECrimeSeverity.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CFaction.h | FABLE_RETAIL_CFACTION_ASSIGN_OUTOFLINE | the copy assignment 0x006BA0D0 of `CFaction`, a declaration only: 0x006BABD0 calls it | 0x006BABD0 |
| engine/CPersistTraits.h | FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN | `CPersistTraits<C3DVector>::TransferBinaryIn` (0x0047CF3F) with its body, for size; 0x004859AD calls it and drops the store of the traits object, which only a visible body allows | 0x0047CF3F 0x004859AD |
| engine/CPersistTraits.h | FABLE_RETAIL_CPERSISTTRAITS_CWIDESTRING_BINARYIN | `CPersistTraits<CWideString>::TransferBinaryIn` with its body, as retail expands it in 0x00410AC0 | 0x00410AC0 |
| engine/CPersistTraits.h | FABLE_RETAIL_CPERSISTTRAITS_INT_BINARYIN | `CPersistTraits<int>::TransferBinaryIn` (0x004B85D0) with its body; the copy of `Transfer<int>` in 0x004B05C0 drops the store of the traits object, as its home does | 0x004B05C0 0x004B85D0 |

**Four functions had a wrong type in their name.** The proof is the type descriptor that the class table in Fable.exe points to.

| Row | Type at HEAD | Type now | Table | Type descriptor | Its text |
|---|---|---|---|---|---|
| 0x0057F95E | `NUISystem::ETextAlignement` in the text, a free function in the name | `EHeroTrainingStatus` | 0x0124F2F4 slot 0 | 0x0137CB08 | `.?AV?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@` |
| 0x004B8680 | `ENumAcceptedBoasts`, in no PDB | `int` | 0x01239378 slot 0 | 0x01378AFC | `.?AV?$CPersistContext_TransferableComponent@H@@` |
| 0x00686240 | `CAppearanceModifierGraphics::CEntry` | `COpinionTransientOffset` | 0x0125BAB0 slot 1 calls it | 0x0137ECE8 | `.?AV?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@` |
| 0x0074DDB0 | `vec_Umove` over `EWeaponClass` | `CPersistContext_TransferableVector<CDefIndex>::Resize` | 0x01268AF0 slot 1 | 0x013824B0 | `.?AV?$CPersistContext_TransferableVector@VCDefIndex@@@@` |

0x00686240 is `CPersistTraits<COpinionTransientOffset>::TransferIn`. Its only call in Fable.exe is the one in 0x00686200, slot 1 of that table, and it reads the same six members that the writer 0x006859F0 writes.

**The functions in the tables are private.** Ego_r.pdb and FableWin.pdb declare `TransferOut`, `TransferIn` and `Resize` of these templates as private virtual functions (letter E). These homes had the letter U or no member name at HEAD.

| Row | Function | Letter before | PDBs |
|---|---|---|---|
| 0x0057F95E | `?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | no member name | FableWin 0x01C21AE4 |
| 0x007AD7D0 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | U | FableWin 0x01E86AD0 |
| 0x00CDCF60 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EPlaceInHeroSouls@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | U | FableWin 0x03B58B80 |
| 0x006859B0 | `?TransferOut@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | U | Ego_r 0x00593BE0; FableWin 0x01F4E800 |
| 0x00686200 | `?TransferIn@?$CPersistContext_TransferableComponent@VCOpinionTransientOffset@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | U | Ego_r 0x00594180; FableWin 0x01F4D5B0 |
| 0x006BAD20 | `?TransferOut@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | U | Ego_r 0x006F6890; FableWin 0x024492C0 |
| 0x006BACE0 | `?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | U | Ego_r 0x006F6810; FableWin 0x02449240 |
| 0x00800430 | `?TransferOut@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | U | Ego_r 0x0045D123; FableWin 0x019EBF92 |
| 0x00800400 | `?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | U | Ego_r 0x0045D101; FableWin 0x019EBF24 |
| 0x0074DDB0 | `?Resize@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEXJ@Z` | no member name | Ego_r 0x004FECBC; FableWin 0x01BFF6DE |

**Two rows for a used copy.** 0x0078FD60 `CTCDivineWrath::FrameUpdate` and 0x00795300 `CTCUnholyPower::FrameUpdate` write the table 0x0123E7D8 of `CIntelligentPointer<CThingCreatureBase>`. Its slot 0, 0x004D6915, is compiled for size in Fable.exe (28 bytes); the copy in these two objects was the speed form of 30 bytes. Both files now define the landed switch `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`, and the copy equals 0x004D6915. The own functions keep their bytes. The rows 0x007934F0 and 0x00798330 include these two files, so they come with them; their text does not change.

**Homes that the slots call.** 0x006859F0 and 0x00686240 (`CPersistTraits<COpinionTransientOffset>`) and 0x009E7F00 (`CPersistTraits<C2DVector>::TransferOut`) take the context, the text and the value by reference in both PDBs; at HEAD they had pointers. The callers 0x006859B0, 0x00686200, 0x00800430 and 0x0040FA20 are in the kit and call the new names. No other call of the three exists in Fable.exe. 0x004AA360 `CPersistTraits<double>::TransferBinaryIn` had pointers and `const` in its name and a local class for the stream; the kit renames the call in 0x004AB710, so the home takes the same name, that of both PDBs, on the shared headers.

**The binary readers of the enum types.** 0x00CDCB50, 0x00CDCEB0, 0x00E258A0, 0x00E75920, 0x00E75AD0, 0x00EB6680, 0x00EB6830 and 0x00F2D5B0 were free `__stdcall` functions with an address in the name. They are `CPersistTraits<T>::TransferBinaryIn`, thiscall without a use of `this`, called by the `Transfer<T>` of the same type.

**One PDB.** `CPersistTraits<C3DVector>::TransferBinaryIn` (0x0047CF3F) stands in FableWin.pdb only. The other names of this kit stand in Ego_r.pdb and FableWin.pdb. Ego_r.pdb gives the plain name of these template functions; its linker folded them, so the decorated spelling is from FableWin.pdb.

**The tables of the quest scripts have no type descriptor.** 0x012C2EC4, 0x012C2ED4, 0x012C2EDC, 0x012E1DA4, 0x012E9764, 0x012E976C, 0x012F0474, 0x012F047C and 0x012FB898 have no RTTI in Fable.exe. The class of each follows from the `Transfer<T>` that stores it: the type T is in the name that both PDBs give that function.

**Callers of the renamed `Transfer<T>`.** The five quest-script instances 0x00E257C0, 0x00E75840, 0x00E759F0, 0x00EB65A0 and 0x00EB6750 had global enums in their names. Their only callers, the `OnPersist` functions 0x00E25750, 0x00E75790 and 0x00EB6520, call them by the PDBs' names at HEAD already, so no caller changes. A comment line of 0x00E25750 still speaks of the invented enum name of the catalog; that row is not in this kit.

**One caller joins because of a used copy.** The object of 0x004B05C0 `CQuestManager::TransferBoasts` holds a copy of `Transfer<int>` 0x004B8D70 and calls it. At HEAD the copy stored a zero into the traits object that Fable.exe does not store. The store goes when the compiler sees the body of the reader 0x004B85D0 `CPersistTraits<int>::TransferBinaryIn`. The body stands in engine/CPersistTraits.h now, behind `FABLE_RETAIL_CPERSISTTRAITS_INT_BINARYIN`, and 0x004B85D0 takes it from there. The copy equals the home now.

**The reader of `C3DVector`.** 0x0047CF3F had two pointers in its name and its own copies of the classes. FableWin.pdb has two references. Its body is the one in engine/CPersistTraits.h that 0x004859AD, its only caller, sees too. 0x00569B30 still calls 0x004B85D0 by the name of another type (`CQuestActivityRecord`); that row belongs to a name kit.

**Order with C_SHADERTAB_1.** A row of this kit includes engine/CFailedAllocationHandler.h, which C_SHADERTAB_1 changed behind a switch that is off by default; this kit changes nothing in it. C_SHADERTAB_1 has landed (b63de6329e).

**0x00B0D360 and 0x00B1A870 join for a copy that differed.** The two `DatabaseSerialise` functions of the particle components held an unused copy of `CPersistTraits<C3DVector>::TransferBinaryIn` compiled for speed; its home 0x0047CF3F, which takes that name in this kit, is compiled for size. One switch that engine/CPersistTraits.h already has (`FABLE_RETAIL_SPLINE_TRAITS_SIZE_PASS29`) makes the copies equal to the home. Their own functions stay byte-equal and keep their names.

**The two groups of call sites that `callkit.py` asks to look at.** 0x004B85D0: 0x00569B30 calls it by the made-up name with `CQuestActivityRecord`, as at HEAD (see the open work). 0x004B8D70: the call at 0x004B9E17 lies behind the end of the row 0x004B9DA0, in a function that has no row, so no landed text binds a name there. All other call sites bind the names of this kit.

**CORRECTION, 2026-12-27, after the landing (1bf449ffb4): two test files change, not three.** Those of 0x00686240 and 0x0074DDB0 are in the kit; that of 0x004AA360 is not, and the row still has its old test. It comes in C_TESTS_1.

**Tests.** Three test files change. The test of 0x004AA360 takes the stream and the value by reference, as the function does now, and checks the same as before: the plain read, the read past the chunk and the refused position. The test of 0x00686240 names the real type and its members and checks the same as before: six fields and the error text. The test of 0x0074DDB0 compared a copy of the made-up function with itself; it links the row's object now and checks that the length and a zero `CDefIndex` reach the vector. The tests of the other rows stay as they are. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x004109A0, 0x00410AC0, 0x00410BE0, 0x004859AD, 0x004AB710, 0x004B05C0, 0x004B8D70, 0x004CC3F0, 0x00580371, 0x005CC1E8, 0x006420F0, 0x00685F80, 0x006BABD0, 0x0074DE50, 0x007AD6D0, 0x007B45A0, 0x00800B90, 0x00CDCA70, 0x00CDCDD0, 0x00CDCF80, 0x00E257C0, 0x00E75840, 0x00E759F0, 0x00EB65A0, 0x00EB6750, 0x00F2D4D0.
- Slot names against the homes: all 142 slots of the 27 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x004B05C0: `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z` (home 0x004109A0, 272 bytes)
  - 0x004B05C0: `??$Transfer@J@CPersistContext@@QAEXPBDAAJABJ@Z` (home 0x00410BE0, 216 bytes)
  - 0x004B05C0: `??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z` (home 0x004045C0, 212 bytes)
  - 0x00B0D360: `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@ABV1@@Z` (home 0x004859AD, 248 bytes)
  - 0x00B1A870: `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@ABV1@@Z` (home 0x004859AD, 248 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x0078FD60, 0x00795300
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x0078FD60, 0x00795300
  - `??$GetTC@VCTCVolumeContainmentTracker@@@CThing@@QAE_NPAPAVCTCVolumeContainmentTracker@@@Z` (home 0x00660E23) in 0x0078FD60, 0x00795300
  - `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` (home 0x005CC447) in 0x0078FD60, 0x00795300
  - `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z` (home 0x00485B44) in 0x00B0D360

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00995030: 0x005DBDA0.
0x00619710 and 0x006197D0, `TransferVector` of the two marker types of `CTCInventoryMap`, were the work of C_PERSTAB_2, which has landed (daae649d29). 0x00569B30 (not in this kit) calls 0x004B85D0 `CPersistTraits<int>::TransferBinaryIn` by a made-up name with `CQuestActivityRecord`, as at HEAD; that is work for a name kit. The third call of 0x004B8D70 in Fable.exe, at 0x004B9E17, stands behind the row 0x004B9DA0 in a function that has no row yet.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 58.
- Behaviour tests (`logs/kit_tests.log`): 58 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 58 rows pass, 0 stop.
- Call targets (step 4c): C_PERSTAB_1: 1672 references, 0 BAD, 0 BAD VALUE, 14 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PERSTAB_1: 58 rows read, 315 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 58 row objects, 0 clashes; 41 new self names, 6 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PERSTAB_1 renamed homes 40 call sites 35 groups to look at 2
- Local classes (`local_models.py`): 56 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 466 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 5 homes, 0x0047CF3F, 0x004B85D0, 0x0057F95E, 0x0074DDB0, 0x00CDCF60, go from strong to pick-any: 5 members of class templates (0x0047CF3F, 0x004B85D0, 0x0057F95E, 0x0074DDB0, 0x00CDCF60).
- Full gate, all steps, on this stage: GATES_PASS on e41b0c005c (`logs/land_check.log`).

## Landing

- Queue subject: land: the component and vector tables of CPersistContext have their own class names, 56 rows
- Body: CPersistContext::Transfer and TransferVector write a small class with a table of two or four functions. Every one of these tables now has the name of its own class template, and every function in it the name and access of the PDBs.
