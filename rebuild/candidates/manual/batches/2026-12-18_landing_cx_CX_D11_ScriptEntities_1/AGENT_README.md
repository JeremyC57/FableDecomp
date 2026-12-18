# CX_D11_ScriptEntities_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

## Scope

Seven NScript predicate failure callbacks and one persistence callback. Retail constructor stores identify each vtable. The first slot identifies the concrete script or nested entity. The callback slot and field access distinguish the selected method. Both debug builds confirm the names, including folded aliases. Each definition uses its existing shared declaration. No header changes, unlisted rows or new type models.

## Evidence

- 00d7dd50  NScript::CQ_HeroSoulsArenaScript::CSummonerToKill::OnPredicateFail. Vtable 012d3c6c at 00d7dcc6, slot 5. Slot 0 00d7dd60 fixes the owner. Decrements CreatureCount at parent +48. Ego_r 00d9dad0 and FableWin 037a2310.
- 00d7f0e0  NScript::CQ_HeroSoulsArenaScript::CHeroSoulsEnemy::OnPredicateFail. Vtable 012d3ee8 at 00d7f056, slot 5. Slot 0 00d7f0f0 fixes the owner. Decrements CreatureCount at parent +48. Ego_r 00d9dad0 and FableWin 037a5390.
- 00d9e9d0  NScript::CQ_MinionCampScript::CBriarRose::OnPredicateFail. Vtable 012d6d0c at 00d9e95c, slot 5. Slot 0 00d9feb0 fixes the owner. Sets MissionFailed at parent +4d. Ego_r 00e9d7a0 and FableWin 037eb1b0.
- 00de1990  NScript::CQ_RansomVictimScript::CVictimsFather::OnPredicateFail. Vtable 012dd190 at 00de1916, slot 5. Slot 0 00de19d0 fixes the owner. Sets MissionFailed at parent +4a after Me.MsgIsKilledBy. Ego_r 00e1b1a0 and FableWin 03880df0.
- 00de1b00  NScript::CQ_RansomVictimScript::CVictim::OnPredicateFail. Vtable 012dd1ac at 00de1a86, slot 5. Slot 0 00de1b40 fixes the owner. Sets MissionFailed at parent +4a after Me.MsgIsKilledBy. Ego_r 00e1b1a0 and FableWin 03885d10.
- 00e2bd50  NScript::CV_AmbushScamScript::CAS_Trickster::OnPredicateFail. Vtable 012e2850 at 00e2bcc6, slot 5. Slot 0 00e2bd60 fixes the owner. Sets TricksterDeadOrLeft at parent +55. Ego_r 00e77a60 and FableWin 039262c0.
- 00e46d00  NScript::CV_BanditCampPathScript::OnPersist. Vtable 012e4a9c at 00e46bea, slot 4. Slot 0 00e477d0 fixes the owner. Transfer of OverheardBanditConversation at +48 supplies the exact field name and data type. Ego_r 00e99b40 and FableWin 03968790.
- 00ecb080  NScript::CV_SickChildScript::CIngredientOwner::OnPredicateFail. Vtable 012f2000 at 00ecafd6, slot 5. Slot 0 00ecb0c0 fixes the owner. Me slot 18 controls clearing the flag at parent +70. Ego_r 00f3b8a0 and FableWin 03a9b690.

## Verification

VC7.1 proved all eight whole objects under the rename map. COFF inspection confirmed each exact external definition in its own row. Strict regrade with includers yielded four MATCH and four RELOCATION_MATCH results with eight behavior passes. No pick-any copies or vftables were emitted. Pending ledger and placeholder checks passed. All eight tracker moves from standin to agree_pdb agree with the batch prediction. No deferred rows in this subset. Other shared script proposals are separate.

## Local landing gate

The full stock gate passed. No old spelling, collision or missing home remained. All 56 candidate reads were resolved. Both owner links returned zero, and only the eight expected names changed. Full trace in logs/gate.log.

```
steps (s): 0=91 0b=11 0e=5 1=16 1e=3 1b=2 2=6 3=8 3d=68 3b=52 4=82 4b=0 4w=0 4p=0 5=110 6=1 6b=328 7=0 7c=21 7d=4 7b=6 8=104 9=0 10=0 total=941
KIT_CX_D11_SCRIPTENTITIES_1_GATES_PASS
```

## Landing

Queue subject: `land: Identify seven script predicate callbacks and a persistence callback (Codex kit CX_D11_ScriptEntities_1)`

Body: Resolve the script entity owners from retail constructor vtables and the two debug symbol sets. Use the existing script declarations for the seven OnPredicateFail handlers and CV_BanditCampPathScript::OnPersist. All eight definitions retain object equality under renaming.
