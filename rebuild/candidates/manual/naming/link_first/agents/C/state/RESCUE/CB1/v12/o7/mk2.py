exec(open(__import__('os').environ['L']+'/v12/o7/mk1.py').read())
def leaf(n,s): return f'?{n}@CGameScriptInterface@@{s}'
HERO=['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_PLAYER','FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTHING','FABLE_RETAIL_CTHING_STATEACCESS','FABLE_RETAIL_CTHING_GETTC_EXPANDED','FABLE_RETAIL_IS_THING_ALIVE','FABLE_RETAIL_CTHINGPHYSICAL','FABLE_RETAIL_CTHINGGAMEOBJECT','FABLE_RETAIL_CTHINGCREATUREBASE','FABLE_RETAIL_CTHINGPLAYERCREATURE']
HI=['engine/CGameScriptInterface.h','fable_string.h','stlport/fable_containers.h','engine/CPlayerManager.h','engine/CPlayer.h','engine/CThing.h','engine/ThingAlive.h','engine/CThingPlayerCreature.h']
w('00891c80',leaf('UpdateMiniGameInfoBar','UBEXM@Z'),'CGameScriptInterface::UpdateMiniGameInfoBar(float) const -- set the bar of the mini-game box',
 ['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CCLASS','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_SCOPED_PTR','FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER','FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','FABLE_RETAIL_CIVCOUNTEDPOINTER','FABLE_RETAIL_CENGINEPRIMITIVEHANDLE','FABLE_RETAIL_CPLAYERGUI','FABLE_RETAIL_CPLAYERGUI_MEMBERS','FABLE_RETAIL_CPLAYERGUI_GETQUESTINFO','FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS','FABLE_RETAIL_CDRAWQUESTINFO_UPDATEMINIGAME'],
 ['engine/CGameScriptInterface.h','engine/CPlayerGui.h','engine/NPlayerGui_CDrawQuestInfo.h'],"""void CGameScriptInterface::UpdateMiniGameInfoBar(float percentage) const
{
    CPlayerGui::Get().GetQuestInfo().UpdateMiniGame(percentage, 0, 0);
}""",343)
w('008913c0',leaf('IsHeroInTavernGame','UBE_NXZ'),'CGameScriptInterface::IsHeroInTavernGame() const -- whether the main player has the tavern game mode (true as well with no player)',
 ['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_PLAYER','FABLE_RETAIL_CMAINGAMECOMPONENT','FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER','FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER'],
 ['engine/CGameScriptInterface.h','fable_string.h','stlport/fable_containers.h','engine/CPlayerManager.h','engine/EPlayerMode.h','engine/CPlayer.h','engine/CMainGameComponent.h'],"""bool CGameScriptInterface::IsHeroInTavernGame() const
{
    CPlayer* player = &CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer();
    return !player || player->HasMode(PLAYER_MODE_TAVERN_GAME);
}""",737)
w('0089e4c0',leaf('AddScreenTitleMessage','UBEXABVCCharString@@M_N@Z'),'CGameScriptInterface::AddScreenTitleMessage(const CCharString&, float, bool) const -- show a title through the hero\'s region display',
 HERO+['FABLE_RETAIL_CTCREGIONDISPLAY'],HI+['engine/CTCRegionDisplay.h'],"""void CGameScriptInterface::AddScreenTitleMessage(const CCharString& message, float duration, bool time_out) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCRegionDisplay* display;                                       // not set when the hero has no display: retail tests the word all the same
        hero->GetTC(&display);
        if (display)
            display->SetCurrentAreaName(message, duration, time_out, false, true);
    }
}""",113)
w('00896e60',leaf('SetPreferredQuickAccessItem','UBEXABVCCharString@@JJ@Z'),'CGameScriptInterface::SetPreferredQuickAccessItem(const CCharString&, long, long) const -- give the hero\'s inventory a preferred item, or take it away with a slot below 0',
 HERO+['FABLE_RETAIL_CTCINVENTORYBASE','FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22'],HI+['engine/CTCInventory.h'],"""void CGameScriptInterface::SetPreferredQuickAccessItem(const CCharString& item_name, long context, long priority) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        CTCInventory* inventory;
        if (hero->GetTC(&inventory) && inventory) {
            if (priority > -1)
                inventory->AddContextSensitivePreferredItem(item_name, context, priority);
            else
                inventory->RemoveContextSensitivePreferredItem(item_name);
        }
    }
}""",312)
w('0089dff0',leaf('EntitySetAlwaysBlockAttacksFromThing','UBEXABVCScriptThing@@0_N@Z'),'CGameScriptInterface::EntitySetAlwaysBlockAttacksFromThing(const CScriptThing&, const CScriptThing&, bool) const -- the entity always blocks the attacks of a thing, or no longer',
 B+['FABLE_RETAIL_CTHING_STATEACCESS','FABLE_RETAIL_IS_THING_ALIVE','FABLE_RETAIL_CTCCOMBAT','FABLE_RETAIL_CTCCOMBAT_ADDTHINGTOALWAYSBLOCK_DECL','FABLE_RETAIL_CTCCOMBAT_REMOVETHINGTOALWAYSBLOCK_DECL'],I+['engine/ThingAlive.h','engine/ECombatAbilityDataType.h','engine/CTCCombat.h'],"""void CGameScriptInterface::EntitySetAlwaysBlockAttacksFromThing(const CScriptThing& entity, const CScriptThing& attacker, bool always_block) const
{
    CThing* p = entity.GetPThing();
    CThing* p_attacker = attacker.GetPThing();
    if (IS_THING_ALIVE(p) && IS_THING_ALIVE(p_attacker)) {
        CTCCombat* combat;
        if (p->GetTC(&combat)) {
            if (always_block)
                combat->AddThingToAlwaysBlock(p_attacker);
            else
                combat->RemoveThingToAlwaysBlock(p_attacker);
        }
    }
}""",459)
w('00890250',leaf('IsEntityWieldingRangedWeapon','UBE_NABVCScriptThing@@@Z'),'CGameScriptInterface::IsEntityWieldingRangedWeapon(const CScriptThing&) const',
 B+['FABLE_RETAIL_CTHING_STATEACCESS','FABLE_RETAIL_IS_THING_ALIVE','FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26'],I+['engine/ThingAlive.h','engine/CTCCarrying.h'],"""bool CGameScriptInterface::IsEntityWieldingRangedWeapon(const CScriptThing& thing) const
{
    CThing* p = thing.GetPThing();
    if (IS_THING_ALIVE(p))
        return CTCCarrying::IsThingCarryingRangedWeapon(*p);
    return false;
}""",198)
w('0088ea50',leaf('EntityGetSex','UBE?AW4ESex@@ABVCScriptThing@@@Z'),'CGameScriptInterface::EntityGetSex(const CScriptThing&) const -- the sex of a creature, 0 for any other thing',
 B+['FABLE_RETAIL_CTHINGPHYSICAL','FABLE_RETAIL_CTHINGGAMEOBJECT','FABLE_RETAIL_CTHINGCREATUREBASE','FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX'],['engine/CGameScriptInterface.h','fable_string.h']+I[1:]+['engine/CThingCreatureBase.h'],"""ESex CGameScriptInterface::EntityGetSex(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        if (p->GetTypeFlags() & 8)
            return static_cast<CThingCreatureBase*>(p)->GetSex();
    }
    return (ESex)0;
}""",513)
w('0089ac10',leaf('MsgOnLevelLoaded','UBE_NAAV?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z'),'CGameScriptInterface::MsgOnLevelLoaded(std::list<CCharString>&) const -- the script names of the levels loaded since the last message frame; whether there are any',
 ['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CWORLD','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CCLASS','FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER','FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD','FABLE_RETAIL_CMESSAGEEVENT','FABLE_RETAIL_CMESSAGEEVENTFILTERS','FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR','FABLE_RETAIL_VISITED_REGIONS_PASS32','FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL','FABLE_RETAIL_CMESSAGEEVENTMANAGER_FOREACH'],
 ['engine/CGameScriptInterface.h','fable_string.h','engine/CWorld.h','engine/CMessageEvent.h','engine/CMessageEventFilters.h','engine/CMessageEventManager.h','engine/CFilter_Bind2.h'],"""// The callback of the template argument (Ego_r.pdb / FableWin.pdb, struct): the world and the list of names.
struct CGameScriptInterface_MsgOnLevelLoaded_Callback {
    const CWorld& World;
    std::list<CCharString>& LevelNames;
    CGameScriptInterface_MsgOnLevelLoaded_Callback(const CWorld& world, std::list<CCharString>& names) : World(world), LevelNames(names) {}
    void operator()(const CMessageEvent& message) const;
};

bool CGameScriptInterface::MsgOnLevelLoaded(std::list<CCharString>& levels) const
{
    long first = GetMinWorldFrameForMessages();
    long last = GetMaxWorldFrameForMessages();
    CWorld* world = World;
    world->GetMessageEventManager().ForEachMessage(
        CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween>(
            CMessageEventFilter_IsOfType(MESSAGE_EVENT_LEVEL_LOADED), CMessageEventFilter_OccuredBetween(first, last)),
        CGameScriptInterface_MsgOnLevelLoaded_Callback(*world, levels));
    return levels.begin() != levels.end();
}""",18)
