# CXD_D11_EntityScriptBindings_2

Base: 56a0fbad14988c3d2750b8f6ebd30d756e13ab03

This set contains 16 factory names and 16 paired active-script tables. All targets were open in the base tracker and passed the pending checker. These are decisions only. Every factory is a shared C and CODEX row. Port them with lane C's counted-pointer constructor at 00ce10b0 and lane B's active-script base constructor at 00ce1110. No source edits or build claims are included.

## Integration

Use engine/CEntityScriptBinding.h and engine/CActiveEntityScript.h with the NScript model. See the existing 00cf66e0 factory for the protected virtual, the const CScriptThing reference and the unsigned 64-bit identifier. Both allocation branches construct the same CActiveEntityScript specialization. Remove the local proxy namespace when the two shared constructor bindings can move together.

The executable's already named CEntityScriptBinding tables identify each parent script independently. Slot 1 is the corresponding CreateActiveEntityScript function. The active table installed inside that function has 00a44880, 00a44840 and 00a447d0 in slots 1 through 3 and 00ce1090 and 00ce10a0 in slots 5 and 6. The factory spelling is present in both Ego_r and FableWin. The active table has one-PDB (Ego_d) evidence.

## Decisions

- **00ddc7d0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_PrisonRaceScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e159f0 and FableWin 03b18b90 name this protected factory for NScript::CQ_PrisonRaceScript. Slot 1 of 012dc950 points to the retail function. It installs 012dca80.
- **012dca80**  `??_7?$CActiveEntityScript@VCQ_PrisonRaceScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00ddc7d0 installs this table after 00ce1110. Slot 4 is 00ddc8e0.
- **00ddeee0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_PrisonWardenGameScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e187e0 and FableWin 03b19010 name this protected factory for NScript::CQ_PrisonWardenGameScript. Slot 1 of 012dcbc4 points to the retail function. It installs 012dcd2c.
- **012dcd2c**  `??_7?$CActiveEntityScript@VCQ_PrisonWardenGameScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00ddeee0 installs this table after 00ce1110. Slot 4 is 00ddeff0.
- **00dec5b0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_RansomVictimChiefsHouseScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e29b40 and FableWin 03b19a10 name this protected factory for NScript::CQ_RansomVictimChiefsHouseScript. Slot 1 of 012ddbd8 points to the retail function. It installs 012ddc04.
- **012ddc04**  `??_7?$CActiveEntityScript@VCQ_RansomVictimChiefsHouseScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dec5b0 installs this table after 00ce1110. Slot 4 is 00dec6c0.
- **00def220**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_SecretPassageScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e2ca80 and FableWin 03b19e90 name this protected factory for NScript::CQ_SecretPassageScript. Slot 1 of 012ddd2c points to the retail function. It installs 012ddf08.
- **012ddf08**  `??_7?$CActiveEntityScript@VCQ_SecretPassageScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00def220 installs this table after 00ce1110. Slot 4 is 00def330.
- **00df3550**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_SummoningTheShipScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e32360 and FableWin 03b1a310 name this protected factory for NScript::CQ_SummoningTheShipScript. Slot 1 of 012de194 points to the retail function. It installs 012de350.
- **012de350**  `??_7?$CActiveEntityScript@VCQ_SummoningTheShipScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00df3550 installs this table after 00ce1110. Slot 4 is 00df3660.
- **00df4a50**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_TentacleKrakenBossFightScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e33dc0 and FableWin 03b1a790 name this protected factory for NScript::CQ_TentacleKrakenBossFightScript. Slot 1 of 012de578 points to the retail function. It installs 012de5e4.
- **012de5e4**  `??_7?$CActiveEntityScript@VCQ_TentacleKrakenBossFightScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00df4a50 installs this table after 00ce1110. Slot 4 is 00df4b60.
- **00dfc100**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_TraderConflictGoodScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e3c4a0 and FableWin 03b1b090 name this protected factory for NScript::CQ_TraderConflictGoodScript. Slot 1 of 012dec50 points to the retail function. It installs 012dee4c.
- **012dee4c**  `??_7?$CActiveEntityScript@VCQ_TraderConflictGoodScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dfc100 installs this table after 00ce1110. Slot 4 is 00dfc210.
- **00e05170**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_TraderEscortScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e47db0 and FableWin 03b1b510 name this protected factory for NScript::CQ_TraderEscortScript. Slot 1 of 012df40c points to the retail function. It installs 012df7d4.
- **012df7d4**  `??_7?$CActiveEntityScript@VCQ_TraderEscortScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00e05170 installs this table after 00ce1110. Slot 4 is 00e05280.
- **00efad80**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCbandit_level_cutsceneScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f78bc0 and FableWin 03b2f560 name this protected factory for NScript::Cbandit_level_cutsceneScript. Slot 1 of 012f6a54 points to the retail function. It installs 012f6a8c.
- **012f6a8c**  `??_7?$CActiveEntityScript@VCbandit_level_cutsceneScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00efad80 installs this table after 00ce1110. Slot 4 is 00efae90.
- **00efb9c0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCHitSwitchTestScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f79c80 and FableWin 03b300d0 name this protected factory for NScript::CHitSwitchTestScript. Slot 1 of 012f6b88 points to the retail function. It installs 012f6bb8.
- **012f6bb8**  `??_7?$CActiveEntityScript@VCHitSwitchTestScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00efb9c0 installs this table after 00ce1110. Slot 4 is 00efbad0.
- **00efbf80**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCGuildSealTriggerTestScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f7a450 and FableWin 03b30550 name this protected factory for NScript::CGuildSealTriggerTestScript. Slot 1 of 012f6c04 points to the retail function. It installs 012f6c3c.
- **012f6c3c**  `??_7?$CActiveEntityScript@VCGuildSealTriggerTestScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00efbf80 installs this table after 00ce1110. Slot 4 is 00efc090.
- **00efda90**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCMarkTestScriptsScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f7c540 and FableWin 03b30ad0 name this protected factory for NScript::CMarkTestScriptsScript. Slot 1 of 012f6d44 points to the retail function. It installs 012f6e60.
- **012f6e60**  `??_7?$CActiveEntityScript@VCMarkTestScriptsScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00efda90 installs this table after 00ce1110. Slot 4 is 00efdba0.
- **00eff5c0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCTonyTestScriptsScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f7e5f0 and FableWin 03b313d0 name this protected factory for NScript::CTonyTestScriptsScript. Slot 1 of 012f6fc0 points to the retail function. It installs 012f7038.
- **012f7038**  `??_7?$CActiveEntityScript@VCTonyTestScriptsScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00eff5c0 installs this table after 00ce1110. Slot 4 is 00eff6d0.
- **00f01150**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCOracleMinigameTestScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f808e0 and FableWin 03b318d0 name this protected factory for NScript::COracleMinigameTestScript. Slot 1 of 012f70f8 points to the retail function. It installs 012f72a8.
- **012f72a8**  `??_7?$CActiveEntityScript@VCOracleMinigameTestScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00f01150 installs this table after 00ce1110. Slot 4 is 00f01260.
- **00f01d20**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_CinemaTestScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f81820 and FableWin 03b31dd0 name this protected factory for NScript::CQ_CinemaTestScript. Slot 1 of 012f7330 points to the retail function. It installs 012f7354.
- **012f7354**  `??_7?$CActiveEntityScript@VCQ_CinemaTestScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00f01d20 installs this table after 00ce1110. Slot 4 is 00f01e30.
- **00f09b10**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_AmbushTradersScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00f8a470 and FableWin 03b0bf80 name this protected factory for NScript::CQ_AmbushTradersScript. Slot 1 of 012f7d70 points to the retail function. It installs 012f8178.
- **012f8178**  `??_7?$CActiveEntityScript@VCQ_AmbushTradersScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00f09b10 installs this table after 00ce1110. Slot 4 is 00f09c20.

## LEFT

None. Both decisions for each factory row are kept together.
