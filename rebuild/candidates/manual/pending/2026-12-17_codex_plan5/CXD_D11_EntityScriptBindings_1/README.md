# CXD_D11_EntityScriptBindings_1

Base: 56a0fbad14988c3d2750b8f6ebd30d756e13ab03

This set contains 16 factory names and 16 paired active-script tables. All targets were open in the base tracker and passed the pending checker. These are decisions only. Every factory is a shared C and CODEX row. Port them with lane C's counted-pointer constructor at 00ce10b0 and lane B's active-script base constructor at 00ce1110. No source edits or build claims are included.

## Integration

Use engine/CEntityScriptBinding.h and engine/CActiveEntityScript.h with the NScript model. See the existing 00cf66e0 factory for the protected virtual, the const CScriptThing reference and the unsigned 64-bit identifier. Both allocation branches construct the same CActiveEntityScript specialization. Remove the local proxy namespace when the two shared constructor bindings can move together.

The executable's already named CEntityScriptBinding tables identify each parent script independently. Slot 1 is the corresponding CreateActiveEntityScript function. The active table installed inside that function has 00a44880, 00a44840 and 00a447d0 in slots 1 through 3 and 00ce1090 and 00ce10a0 in slots 5 and 6. The factory spelling is present in both Ego_r and FableWin. The active table has one-PDB (Ego_d) evidence.

## Decisions

- **00ce0ef0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCPersonalScript_GlobalThingsScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00cc7ac0 and FableWin 03b0ac70 name this protected factory for NScript::CPersonalScript_GlobalThingsScript. Slot 1 of 012c31f0 points to the retail function. It installs 012c3578.
- **012c3578**  `??_7?$CActiveEntityScript@VCPersonalScript_GlobalThingsScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00ce0ef0 installs this table after 00ce1110. Slot 4 is 00ce11b0.
- **00d7c2e0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HeroSoulsThunderScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00d9c690 and FableWin 03b13950 name this protected factory for NScript::CQ_HeroSoulsThunderScript. Slot 1 of 012d364c points to the retail function. It installs 012d3978.
- **012d3978**  `??_7?$CActiveEntityScript@VCQ_HeroSoulsThunderScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d7c2e0 installs this table after 00ce1110. Slot 4 is 00d7c3f0.
- **00d7fab0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HeroSoulsArenaScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00da0310 and FableWin 03b13dd0 name this protected factory for NScript::CQ_HeroSoulsArenaScript. Slot 1 of 012d3c34 points to the retail function. It installs 012d3fe0.
- **012d3fe0**  `??_7?$CActiveEntityScript@VCQ_HeroSoulsArenaScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d7fab0 installs this table after 00ce1110. Slot 4 is 00d7fbc0.
- **00d82210**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HeroSoulsBriarScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00da4cd0 and FableWin 03b14250 name this protected factory for NScript::CQ_HeroSoulsBriarScript. Slot 1 of 012d42e4 points to the retail function. It installs 012d4428.
- **012d4428**  `??_7?$CActiveEntityScript@VCQ_HeroSoulsBriarScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d82210 installs this table after 00ce1110. Slot 4 is 00d82320.
- **00d844a0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HeroSoulsMotherScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00da7ca0 and FableWin 03b146d0 name this protected factory for NScript::CQ_HeroSoulsMotherScript. Slot 1 of 012d4758 points to the retail function. It installs 012d47c0.
- **012d47c0**  `??_7?$CActiveEntityScript@VCQ_HeroSoulsMotherScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d844a0 installs this table after 00ce1110. Slot 4 is 00d845b0.
- **00d89580**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HeroSoulsNostroScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00dae6c0 and FableWin 03b14fd0 name this protected factory for NScript::CQ_HeroSoulsNostroScript. Slot 1 of 012d4e68 points to the retail function. It installs 012d4f84.
- **012d4f84**  `??_7?$CActiveEntityScript@VCQ_HeroSoulsNostroScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d89580 installs this table after 00ce1110. Slot 4 is 00d89690.
- **00d8a960**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HerosOldHouseScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00db04b0 and FableWin 03b15450 name this protected factory for NScript::CQ_HerosOldHouseScript. Slot 1 of 012d5074 points to the retail function. It installs 012d5114.
- **012d5114**  `??_7?$CActiveEntityScript@VCQ_HerosOldHouseScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d8a960 installs this table after 00ce1110. Slot 4 is 00d8aa70.
- **00d915b0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HobbeCaveScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00db81f0 and FableWin 03b158d0 name this protected factory for NScript::CQ_HobbeCaveScript. Slot 1 of 012d5828 points to the retail function. It installs 012d5b70.
- **012d5b70**  `??_7?$CActiveEntityScript@VCQ_HobbeCaveScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d915b0 installs this table after 00ce1110. Slot 4 is 00d916c0.
- **00d9d930**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_HobbeToothContestScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00dc6b60 and FableWin 03b15e50 name this protected factory for NScript::CQ_HobbeToothContestScript. Slot 1 of 012d679c points to the retail function. It installs 012d6c44.
- **012d6c44**  `??_7?$CActiveEntityScript@VCQ_HobbeToothContestScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d9d930 installs this table after 00ce1110. Slot 4 is 00d9da40.
- **00d9ffd0**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_MinionCampScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00dcbb40 and FableWin 03b165e0 name this protected factory for NScript::CQ_MinionCampScript. Slot 1 of 012d6d04 points to the retail function. It installs 012d6e5c.
- **012d6e5c**  `??_7?$CActiveEntityScript@VCQ_MinionCampScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00d9ffd0 installs this table after 00ce1110. Slot 4 is 00da00e0.
- **00da8320**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_MinionClifftopChaseScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00dd4b00 and FableWin 03b16d90 name this protected factory for NScript::CQ_MinionClifftopChaseScript. Slot 1 of 012d7310 points to the retail function. It installs 012d7844.
- **012d7844**  `??_7?$CActiveEntityScript@VCQ_MinionClifftopChaseScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00da8320 installs this table after 00ce1110. Slot 4 is 00da8430.
- **00db8520**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_NewOakValeIntroScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00de7a70 and FableWin 03b17310 name this protected factory for NScript::CQ_NewOakValeIntroScript. Slot 1 of 012d8370 points to the retail function. It installs 012d95b0.
- **012d95b0**  `??_7?$CActiveEntityScript@VCQ_NewOakValeIntroScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00db8520 installs this table after 00ce1110. Slot 4 is 00db8630.
- **00dc0170**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_OakValeBanditRaidScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00df19b0 and FableWin 03b17790 name this protected factory for NScript::CQ_OakValeBanditRaidScript. Slot 1 of 012d9ec0 points to the retail function. It installs 012d9f9c.
- **012d9f9c**  `??_7?$CActiveEntityScript@VCQ_OakValeBanditRaidScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dc0170 installs this table after 00ce1110. Slot 4 is 00dc0280.
- **00dc8700**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_OpeningGraveyardSecretPassageScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00dfaf70 and FableWin 03b17c10 name this protected factory for NScript::CQ_OpeningGraveyardSecretPassageScript. Slot 1 of 012da390 points to the retail function. It installs 012daa38.
- **012daa38**  `??_7?$CActiveEntityScript@VCQ_OpeningGraveyardSecretPassageScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dc8700 installs this table after 00ce1110. Slot 4 is 00dc8810.
- **00dcf790**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_OrchardFarmRaidScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e04810 and FableWin 03b18190 name this protected factory for NScript::CQ_OrchardFarmRaidScript. Slot 1 of 012db2bc points to the retail function. It installs 012db50c.
- **012db50c**  `??_7?$CActiveEntityScript@VCQ_OrchardFarmRaidScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dcf790 installs this table after 00ce1110. Slot 4 is 00dcf8a0.
- **00dd9300**  `?CreateActiveEntityScript@?$CEntityScriptBinding@VCQ_PrisonEscapeRescueMotherScript@NScript@@@@MAE?AV?$CCountedPointer@VCActiveEntityScriptBase@@@@ABVCScriptThing@@_K@Z`  
  Ego_r 00e109f0 and FableWin 03b18710 name this protected factory for NScript::CQ_PrisonEscapeRescueMotherScript. Slot 1 of 012dbafc points to the retail function. It installs 012dc584.
- **012dc584**  `??_7?$CActiveEntityScript@VCQ_PrisonEscapeRescueMotherScript@NScript@@@@6B@`  
  one-PDB (Ego_d), PUB32. The typed factory at 00dd9300 installs this table after 00ce1110. Slot 4 is 00dd9410.

## LEFT

None. Both decisions for each factory row are kept together.
