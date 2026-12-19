import sys; sys.path.insert(0,'tools'); from gentest import build
def H(name, stmt): return 'static void %s(FakeGame&, MasterData& md, int f) { %s }\n'%(name,stmt)
TERM='    Reset(); g.terminateAt = 0; Go(); CHECK(g.frames == 0 && g.boastFailed == 0 && g.boastCompleted == 0 && g.infoShown == 0);\n'
rows={}
# A: flag true; cleared -> info + failure
for a,fl,i,txt in [('00ce4770','DarkwoodAllTradersAlive',9,'FAILED_ALLTRADERSALIVE'),('00ce4a40','MadBomberNoBombsExplode',20,'FAILED_NOBOMBSGOOFF'),
                   ('00ce4df0','HobbeCaveBoyUnharmed',23,'FAILED_BOYNOHARM'),('00ce4f20','BanditCampKillNoBandits',24,'FAILED_KILLNOBANDIT')]:
    T='TEXT_QST_BOAST_STATE_'+txt
    rows[a]=(H('Clear','if (f == 2) md.%s = false;'%fl),
 TERM+f'''    Reset(); m.{fl} = true; g.completedAt = 4; Go(); CHECK(g.boastCompleted == {i} && g.boastFailed == 0 && g.frames == 4 && g.infoShown == 0);
    Reset(); m.{fl} = true; g.failedAt = 3; Go(); CHECK(g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 3 && g.infoShown == 0);
    Reset(); m.{fl} = true; g.hook = Clear; g.clickedAt = 5; g.completedAt = 9; Go(); CHECK(Info("{T}") && g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 5);
    Reset(); m.{fl} = true; g.hook = Clear; g.terminateAt = 4; Go(); CHECK(g.infoShown == 1 && g.boastFailed == 0 && g.boastCompleted == 0 && g.frames == 4);
''')
# B/C: success flag -> info + completed; failed (and completed without flag) -> failed
for a,fl,i,txt,strict in [('00ce54f0','BanditCampKillManyBandits',27,'SUCCESS_KILLMANYBANDITS',False),('00ce57a0','AmbushTradersAllGuardsDead',11,'SUCCESS_KILLALLGUARDS',True),('00ce58e0','AmbushTradersAllTradersDead',12,'SUCCESS_KILLALLTRADERS',True)]:
    T='TEXT_QST_BOAST_STATE_'+txt
    rows[a]=(H('Set','if (f == 2) md.%s = true;'%fl),
 TERM+f'''    Reset(); g.hook = Set; g.clickedAt = 5; Go(); CHECK(Info("{T}") && g.boastCompleted == {i} && g.boastFailed == 0 && g.frames == 5);
    Reset(); g.failedAt = 1; Go(); CHECK(g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 1 && g.infoShown == 0);
    Reset(); g.completedAt = 1; Go(); CHECK(g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 1 && g.infoShown == 0);
    Reset(); g.hook = Set; g.terminateAt = 3; Go(); CHECK(g.infoShown == 1 && g.boastFailed == 0 && g.boastCompleted == 0 && g.frames == 3);
''')
rows['00ce5a20']=(H('Kill','if (f == 2) md.AmbushTradersKillCount = 1;')+H('KillSpy','if (f == 2) { md.AmbushTradersKillCount = 1; md.AmbushTradersSpyDead = true; }'),
 TERM+'''    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == 13 && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.hook = Kill; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_KILLNOONE") && g.boastFailed == 13 && g.boastCompleted == 0 && g.frames == 5);
    Reset(); g.hook = KillSpy; Go(); CHECK(g.infoShown == 0 && g.boastFailed == 13 && g.boastCompleted == 0 && g.frames == 2);
    Reset(); m.AmbushTradersKillCount = 2; g.completedAt = 0; Go(); CHECK(g.infoShown == 0 && g.boastFailed == 0 && g.boastCompleted == 0 && g.frames == 0);
''')
rows['00ce5a20']=(rows['00ce5a20'][0], rows['00ce5a20'][1].replace('m.AmbushTradersKillCount = 2; g.completedAt = 0; Go(); CHECK(g.infoShown == 0 && g.boastFailed == 0','m.AmbushTradersKillCount = 2; m.AmbushTradersSpyDead = true; g.completedAt = 0; Go(); CHECK(g.infoShown == 0 && g.boastFailed == 13'))
rows['00ce5b60']=(H('Hire','if (f == 2) md.AmbushTradersBanditHireCount = 1;'),
 TERM+'''    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == 14 && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.hook = Hire; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_HIRENOBANDITS") && g.boastFailed == 14 && g.boastCompleted == 0 && g.frames == 5);
    Reset(); m.AmbushTradersBanditHireCount = 1; g.completedAt = 0; g.clickedAt = 0; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_HIRENOBANDITS") && g.boastFailed == 14 && g.frames == 0);
''')
for a,fl,i,txt in [('00ce6090','HangingTreeGuardKilled',33,'FAILED_PROTECTBOTHGUARDS'),('00ce61b0','HangingTreeBanditKilled',32,'FAILED_PROTECTBANDITS')]:
    T='TEXT_QST_BOAST_STATE_'+txt
    rows[a]=(H('Kill','if (f == 2) md.%s = true;'%fl),
 TERM+f'''    Reset(); g.completedAt = 3; g.failedAt = 1; Go(); CHECK(g.boastCompleted == {i} && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.hook = Kill; g.clickedAt = 5; Go(); CHECK(Info("{T}") && g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 5);
''')
for a,fl,i,txt in [('00ce5250','OrchardFarmBanditKilled',18,'FAILED_PROTECTBANDITS'),('00ce53a0','OrchardFarmGuardKilled',19,'FAILED_PROTECTGUARDS')]:
    T='TEXT_QST_BOAST_STATE_'+txt
    rows[a]=(H('Kill','if (f == 2) md.%s = true;'%fl),
 TERM+f'''    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == {i} && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == {i} && g.boastCompleted == 0 && g.infoShown == 0 && g.frames == 3);
    Reset(); g.hook = Kill; g.clickedAt = 5; Go(); CHECK(Info("{T}") && g.boastFailed == {i} && g.boastCompleted == 0 && g.frames == 5);
    Reset(); m.{fl} = true; g.completedAt = 0; g.clickedAt = 0; Go(); CHECK(Info("{T}") && g.boastFailed == {i} && g.boastCompleted == 0);
''')
rows['00ce5c80']=(H('Exceed','if (f == 2) md.BountyHuntTimeLimitExceeded = true;'),
 TERM+'''    Reset(); m.BountyHuntWithinTimeLimit = true; g.completedAt = 3; Go(); CHECK(g.boastCompleted == 15 && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.completedAt = 3; Go(); CHECK(g.boastFailed == 15 && g.boastCompleted == 0 && g.frames == 3 && g.infoShown == 0);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 15 && g.boastCompleted == 0 && g.frames == 3 && g.infoShown == 0);
    Reset(); g.hook = Exceed; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_TIMELIMIT") && g.boastFailed == 15 && g.frames == 5);
''')
rows['00ce48a0']=(H('Zero','if (f == 2) md.DarkwoodPickpocketedAllTraders = 0;'),
 TERM+'''    Reset(); m.DarkwoodPickpocketedAllTraders = 1; g.hook = Zero; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_PERP_DEATH") && g.boastFailed == 10 && g.frames == 5);
    Reset(); m.DarkwoodPickpocketedAllTraders = 1; g.failedAt = 3; Go(); CHECK(g.boastFailed == 10 && g.infoShown == 0 && g.frames == 3);
    Reset(); m.DarkwoodPickpocketedAllTraders = 2; g.completedAt = 3; Go(); CHECK(g.boastCompleted == 10 && g.boastFailed == 0 && g.frames == 3);
    Reset(); m.DarkwoodPickpocketedAllTraders = 1; g.completedAt = 3; Go(); CHECK(g.boastFailed == 10 && g.boastCompleted == 0 && g.infoShown == 0 && g.frames == 3);
''')
rows['00ce4410']=(H('Stolen','if (f == 2) md.OFBRCratesStolen = true;')+H('Safe','if (f == 2) md.OFBR_NoCratesWereStolen = true;'),
 TERM+'''    Reset(); g.hook = Stolen; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NOCRATESSTOLEN") && g.boastFailed == 17 && g.frames == 5);
    Reset(); g.hook = Safe; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_SUCCESS_NOCRATESSTOLEN") && g.boastCompleted == 17 && g.boastFailed == 0 && !m.OFBR_NoCratesWereStolen && g.frames == 5);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 17 && g.infoShown == 0 && g.frames == 3);
    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == 17 && g.infoShown == 0 && g.frames == 3);
''')
rows['00ce4290']=(H('Hurt','if (f == 2) { FakeGame* p = md.AmbushTradersKillCount ? 0 : 0; (void)p; }'),
 '''    Reset(); g.terminateAt = 0; Go(); CHECK(g.frames == 0 && g.boastFailed == 0 && g.boastCompleted == 0 && g.infoShown == 0);
    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == 3 && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 3 && g.infoShown == 0 && g.frames == 3);
    Reset(); g.hook = Drop; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NODAMAGE") && g.boastFailed == 3 && g.frames == 5);
    Reset(); g.hook = Heal; g.completedAt = 4; Go(); CHECK(g.boastCompleted == 3 && g.boastFailed == 0 && g.infoShown == 0 && g.frames == 4);
    Reset(); g.hook = HealThenDrop; g.clickedAt = 6; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NODAMAGE") && g.boastFailed == 3 && g.frames == 6);
''')
rows['00ce4290']=('static void Drop(FakeGame& gg, MasterData&, int f) { if (f == 2) gg.health = 80.0f; }\n'
 'static void Heal(FakeGame& gg, MasterData&, int f) { if (f == 2) gg.health = 120.0f; }\n'
 'static void HealThenDrop(FakeGame& gg, MasterData&, int f) { if (f == 2) gg.health = 120.0f; if (f == 3) gg.health = 110.0f; }\n', rows['00ce4290'][1])
rows['00ce3f50']=('static void Dress(FakeGame& gg, MasterData&, int f) { if (f == 2) gg.unclothed = false; }\n'
 'static void Shield(FakeGame& gg, MasterData&, int f) { if (f == 2) gg.hero.shield = true; }\n',
 '''    Reset(); g.terminateAt = 0; Go(); CHECK(g.removedClothing == 1 && g.cancelledAbility == 4 && g.frames == 0 && g.boastFailed == 0 && g.boastCompleted == 0);
    Reset(); g.completedAt = 3; Go(); CHECK(g.boastCompleted == 1 && g.boastFailed == 0 && g.frames == 3 && g.hero.abilityAsked == 4);
    Reset(); g.hook = Dress; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NAKED") && g.boastFailed == 1 && g.frames == 5);
    Reset(); g.hook = Shield; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NAKED") && g.boastFailed == 1 && g.frames == 5);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 1 && g.infoShown == 0 && g.frames == 3);
''')
rows['00ce3d90']=('static void Wield(FakeGame& gg, MasterData&, int f) { if (f == 4) gg.wielding = true; }\n'
 'static void Aggro(FakeGame& gg, MasterData&, int f) { if (f == 4) gg.hero.aggressive = true; }\n',
 '''    Reset(); g.terminateAt = 0; Go(); CHECK(g.sheathed == 1 && g.frames == 0 && g.boastFailed == 0 && g.boastCompleted == 0);
    Reset(); g.wielding = true; g.wieldUntil = 2; g.completedAt = 4; Go(); CHECK(g.sheathed == 1 && g.boastCompleted == 6 && g.boastFailed == 0 && g.infoShown == 0 && g.frames == 4);
    Reset(); g.wielding = true; g.wieldUntil = 2; g.hook = Wield; g.clickedAt = 6; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NOWEAPONS") && g.boastFailed == 6 && g.frames == 6);
    Reset(); g.hook = Aggro; g.clickedAt = 6; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_NOWEAPONS") && g.boastFailed == 6 && g.frames == 6);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 6 && g.infoShown == 0 && g.frames == 3);
    Reset(); g.wielding = true; g.terminateAt = 1; Go(); CHECK(g.frames == 1 && g.boastFailed == 0 && g.boastCompleted == 0);
''')
for a,(h,mn) in sorted(rows.items()): build(a,h,mn)
print(len(rows))
