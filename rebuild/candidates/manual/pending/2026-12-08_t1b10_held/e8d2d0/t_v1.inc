void NScript::CV_GhostGrannyNecklaceScript::GhostGrannyHints()
{
    if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
        if (IsActiveThreadTerminating()) return;
        return;
    }
    while (!HeroKnowsAboutNecklace) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    while (!Game->IsLevelLoaded("Greatwood_3")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    CScriptThing gettingColder = Game->GetThingWithScriptName("M_GhostGrannyGettingColder");
    CScriptThing murderPoint = Game->GetThingWithScriptName("M_GhostGrannyMurderPoint");
    CScriptThing giveNecklace = Game->GetThingWithScriptName("M_GhostGrannyGiveNecklace");
    CScriptThing heroPoint = Game->GetThingWithScriptName("M_HeroPointForGetNecklaceCS");
    CScriptThing ghost = Game->CreateCreature("CREATURE_GHOST_VILLAGER_FEMALE", gettingColder.GetPos(), "", false);
    Game->EntitySetAllStategroupsEnabled(ghost, false);
    Game->EntitySetTargetable(ghost, false);
    CScriptGameResourceObjectScriptedThingBase seh_ghost;
    if (seh_ghost.IsValid()) seh_ghost.Release();
    while (!Game->StartScriptingEntity(ghost, seh_ghost, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    long spawnDistance = pGlobalScriptDef->GGN_GhostSpawnDistance;
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        if (BanditKilled) {
            if (IsActiveThreadTerminating()) return;
            Game->RemoveThing(ghost, false, true);
            ghost = Game->CreateCreatureNearby("CREATURE_GHOST_VILLAGER_FEMALE", Game->GetHero().GetPos(), (float)pGlobalScriptDef->GGN_GhostSpawnNearby, "", false);
            Game->EntitySetAsDrawable(ghost, false);
            Game->EntitySetAllStategroupsEnabled(ghost, false);
            Game->EntitySetTargetable(ghost, false);
            if (seh_ghost.IsValid()) seh_ghost.Release();
            while (!Game->StartScriptingEntity(ghost, seh_ghost, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            while (!Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["GRAN"] = seh_ghost;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_GHOSTGRANNY_NECKLACE", cast, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            Game->GiveHeroObject("OBJECT_GHOST_GRANNY_NECKLACE", -1, false);
            return;
        } else {
            if (IsActiveThreadTerminating()) return;
            if (IsDistanceBetweenThingsUnder(gettingColder, Game->GetHero(), (float)spawnDistance) && !WarnedGettingCold) {
                if (IsActiveThreadTerminating()) return;
                Game->CreateEffect("Ghost_Appear_01", gettingColder.GetPos(), "", 0.0f, false, false);
                Game->EntityTeleportToThing(ghost, gettingColder, false);
                {
                    CScriptGameResourceObjectMovieBase movie;
                    Game->StartMovieSequence("", movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    if (Game->GetHealth(seh_ghost.GetScriptThing()) > 0.0f) {
                        seh_ghost.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_ghost.IsPerformingScriptTask()) {
                            Game->NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                }
                WarnedGettingCold = true;
            }
            if (IsDistanceBetweenThingsUnder(murderPoint, Game->GetHero(), (float)spawnDistance) && !GuidedToBanditLocation) {
                if (IsActiveThreadTerminating()) return;
                CScriptThing bandit = Game->GetThingWithScriptName("GhostGrannyBandit");
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                CScriptGameResourceObjectScriptedThingBase seh_bandit;
                Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                Game->StartScriptingEntity(bandit, seh_bandit, SCRIPT_AI_PRIORITY_HIGHEST);
                std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cast;
                cast["BANDIT"] = seh_bandit;
                cast["HERO"] = seh_hero;
                cast["GRAN"] = seh_ghost;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                Game->FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_GHOSTGRANNY_MURDERED", cast, 0, 0, false, true);
                Game->FixMovieSequenceCamera(false);
                GuidedToBanditLocation = true;
            }
            if (ghost.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (Game->GetHealth(seh_ghost.GetScriptThing()) > 0.0f) {
                    seh_ghost.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                    while (seh_ghost.IsPerformingScriptTask()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) return;
                    }
                    if (IsActiveThreadTerminating()) return;
                }
            }
        }
    }
}
