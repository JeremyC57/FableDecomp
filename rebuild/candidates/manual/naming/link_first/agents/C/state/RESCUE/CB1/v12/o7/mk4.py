exec(open(__import__('os').environ['L']+'/v12/o7/mk3.py').read())
HQ=[x for x in HI if x!='engine/ThingAlive.h']+['engine/ThingAlive.h']
w('00896a30',leaf('SetQuestCardObjective','UBEXABVCCharString@@000@Z'),'CGameScriptInterface::SetQuestCardObjective(const CCharString&, const CCharString&, const CCharString&, const CCharString&) const -- a new objective on a quest card; the hero hears it unless the card is a vignette',
 [x for x in HERO if x not in('FABLE_RETAIL_IS_THING_ALIVE',)]+['FABLE_RETAIL_IS_THING_ALIVE','FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER','FABLE_RETAIL_CQUESTMANAGER','FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE','FABLE_RETAIL_CQUESTMANAGER_CARDFROMSCRIPTNAME','FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE','FABLE_RETAIL_CTCQUESTCARD','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE','FABLE_RETAIL_CCOUNTEDPOINTER','FABLE_RETAIL_CDEFSTRINGTABLE','FABLE_RETAIL_CCLASS','FABLE_RETAIL_CBASEOBJECT','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTCQUESTCARD_ACCESSORS','FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE','FABLE_RETAIL_CTCSOUNDPLAYER'],HQ+['engine/CQuestManager.h','engine/CTCQuestCard.h','engine/CTCSoundPlayer.h'],"""void CGameScriptInterface::SetQuestCardObjective(const CCharString& quest_name, const CCharString& objective, const CCharString& region_1,
                                                 const CCharString& region_2) const
{
    if (CQuestManager::Get().SetQuestCardObjective(quest_name, objective, region_1, region_2) && CQuestManager::Get().IsQuestActive(quest_name)) {
        CThing* card = CQuestManager::Get().GetActiveQuestCardFromScriptName(quest_name);
        if (card && !card->IsDead()) {
            CTCQuestCard* quest_card;
            if (card->GetTC(&quest_card) && !quest_card->IsVignette()) {
                CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
                if (IS_THING_ALIVE(hero)) {
                    CTCSoundPlayer* sound_player;
                    if (hero->GetTC(&sound_player))
                        sound_player->PlayAttachedCriteria("LOG_ENTRY", false, true, false, -1);
                }
            }
        }
    }
}""",296)
w('0089b110',leaf('StartMovieSequence','UAEXABVCCharString@@AAVCScriptGameResourceObjectMovieBase@@@Z'),'CGameScriptInterface::StartMovieSequence(const CCharString&, CScriptGameResourceObjectMovieBase&) -- wait for the last movie and the paused game, then start a movie sequence that lasts as long as the resource',
 HERO+['FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX','FABLE_RETAIL_CTCBOASTUI','FABLE_RETAIL_CTCBOASTUI_ACTIVE_PASS26','FABLE_RETAIL_CPLAYERGUI','FABLE_RETAIL_CSUBTITLERENDERER','FABLE_RETAIL_CSUBTITLERENDERER_ISGAMEPAUSEDFLAGSET','FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS','FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING','FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE','FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29','FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX'],HI+['engine/CCountedPointer.h','engine/CScriptThing.h','engine/CScriptGameResourceObjectScriptedThing.h','engine/CTCBoastUI.h','engine/CPlayerGui.h','engine/CScriptGameResourceObjectMovie.h','engine/NTCScriptedControl_CActionTalkBase.h'],"""void CGameScriptInterface::StartMovieSequence(const CCharString& script_name, CScriptGameResourceObjectMovieBase& movie)
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCBoastUI* boast_ui;
        if (hero->GetTC(&boast_ui))
            boast_ui->AllowUIToOpen(false);
    }
    while (InMovieSequence)
        NewScriptFrame();
    while (CPlayerGui::Get().GetSubtitleRenderer().IsGamePausedFlagSet())
        NewScriptFrame();
    InMovieSequence = true;
    StartLetterBox(0.0f, 0.5f, 16.0f / 9.0f);
    CancelAbilitiesForCutscene();
    movie.SetImplementation(new CScriptGameResourceObjectMovie(*this, true));
    NTCScriptedControl::CActionTalkBase::ResetLastCameraTagIndex();
}""",370)
w('008a03f0',leaf('ClearThingBestEnemyTarget','UBEXABVCScriptThing@@@Z'),'CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing&) const -- the thing chooses its own target again',
 ['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CCHARSTRING']+B[1:]+['FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE','FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME'],['engine/CGameScriptInterface.h','fable_string.h']+I[1:]+['engine/CTCTargetingAI.h'],"""void CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CTCTargetingAI* targeting;
        if (thing.GetPThing()->GetTCOfLeafType(&targeting))
            targeting->SetScriptTargetOverride(0);
    }
}""",452)
