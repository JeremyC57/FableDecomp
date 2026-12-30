exec(open('b1.py').read().split("W('00406770'")[0])
import re
def L(r):
    t=open('../in/C_NTEXT_1/src/%s.cpp'%r,encoding='latin1').read(); return re.search(r'^// Leaf: *(\S+)',t,re.M)[1]
N='no PDB name set lists this instance; the STLport 4.6 name on the proven types'
TH='BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING '
W('00771230','CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- draws the graphic appearance of the thing, if it has one','?DrawPreparePrimitivesForRendering@CTCDriverBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z',18,TH+'C3DVECTOR VT_CTCDRIVERBASE CTCGRAPHICAPPEARANCE_DRAW','fable_string.h engine/ETCInterfaceType.h engine/CThing.h engine/CTCDriverBase.h engine/NGraphicAppearance_CTCGraphicAppearance.h','''void CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    NGraphicAppearance::CTCGraphicAppearance* appearance = ParentThing->GetTCGraphicAppearance();
    if (appearance)
        appearance->Draw(info);
}''','Slot 11 of the class table 0x0126A79C. Callee: NGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE4E0, reached by a jump.')
W('0083ba70','CThingHolySite::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- the preparation of the base class, then the graphic appearance','?DrawPreparePrimitivesForRendering@CThingHolySite@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z',41,TH+'C3DVECTOR CTHINGPHYSICAL CTHINGPHYSICAL_OVERRIDES CTHINGGAMEOBJECT CTHINGHOLYSITE_OVERRIDES CTCGRAPHICAPPEARANCE_DRAW','fable_string.h engine/ETCInterfaceType.h engine/CEnginePrimitivePrepareInfo.h engine/CThingHolySite.h engine/NGraphicAppearance_CTCGraphicAppearance.h','''bool CThingHolySite::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (CThingPhysical::DrawPreparePrimitivesForRendering(info)) {
        PTCGraphicAppearance->Draw(info);
        return true;
    }
    return false;
}''','Slot 36 of the class table 0x012452DC. Callees: CThingPhysical::DrawPreparePrimitivesForRendering 0x006A64D0,\nNGraphicAppearance::CTCGraphicAppearance::Draw 0x004BE4E0.')
QM='CCHARSTRING CWIDESTRING STLP_MAP CQUESTMANAGER CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES '
W('00891870','CGameScriptInterface::IsHeroOnQuest() const -- whether a quest that is no vignette is between its start and finish screens','?IsHeroOnQuest@CGameScriptInterface@@UBE_NXZ',0,'NSCRIPT '+QM,'fable_string.h engine/CTBaseSingletonNoDefaultAlloc.h engine/CQuestManager.h engine/CGameScriptInterface.h','''bool CGameScriptInterface::IsHeroOnQuest() const
{
    return CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().IsBetweenQuestStartAndFinishScreensIgnoringVignettes();
}''','Callee: 0x004B1110, on the one quest manager 0x013B89FC.')
HP='NSCRIPT PLAYER BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE CTHING_GETTC_EXPANDED CTCHEROSTATS CTCHEROSTATS_BRIBE CTCHEROSTATS_RESETDEATHDEFAULTS'
HI='engine/CThingPlayerCreature.h engine/CPlayer.h engine/CPlayerManager.h engine/CTCHeroStats.h engine/CGameScriptInterface.h'
for r,n,c,a,d in (('00896fd0','ResetDeathRecoveryMarkerNameToDefault','ResetDeathRecoverMarkerNameToDefault','0x0057A5A5','the live hero wakes up at the default marker again'),('008970f0','ResetWhetherToFailQuestOnDeathToDefault','ResetWhetherToFailQuestOnDeathToDefault','0x0057A5B6','a death of the live hero fails the quest again')):
    W(r,'CGameScriptInterface::%s() const -- %s'%(n,d),'?%s@CGameScriptInterface@@UBEXXZ'%n,0,HP,HI,'''void CGameScriptInterface::%s() const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCHeroStats* stats;
        if (hero->GetTC(TCI_HERO_STATS, &stats))
            stats->%s();
    }
}'''%(n,c),'Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the component map 0x0040F020,\nCTCHeroStats::%s %s.'%(c,a))
W('004b1110','CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const -- whether a quest that is no vignette is between its start and finish screens','?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QBE_NXZ',133,TH+'CTHING_STATEACCESS CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE CQUESTMANAGER CQUESTMANAGER_REGIONLOCK CQUESTMANAGER_CARDFROMSCRIPTNAME CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES CCOUNTEDPOINTER CDEFSTRINGTABLE CTCQUESTCARD CTCQUESTCARD_STATGETINTERFACETYPE CTCQUESTCARD_ACCESSORS CTCQUESTCARD_ISVIGNETTE','fable_string.h stlport/fable_containers.h engine/CThing.h engine/CThingPlayerCreature.h engine/CTCQuestCard.h engine/CQuestManager.h','''bool CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const
{
    for (unsigned long i = 0; i < BetweenStartAndEndScreenQuests.size(); ++i) {
        const CThing* card = GetActiveQuestCardFromScriptName(BetweenStartAndEndScreenQuests[i]);
        const CTCQuestCard* quest_card;
        if (card && !card->IsDead() && card->PeekTC(&quest_card) && !quest_card->IsVignette())
            return true;
    }
    return false;
}''','Callees: GetActiveQuestCardFromScriptName 0x004B0C80, the const LowerBound of the component map 0x004365B0, CTCQuestCard::IsVignette 0x007022E0.')
W('00637980','NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node) -- takes a node out of the list of its cell',L('00637980'),72,'CTHINGMAPMANAGER_PLACE_PASS27 MAP_VALIDATE CTHINGMAPMANAGER CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL','engine/CThingMapManager.h','''namespace NThingMap {

void CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node)
{
    if (node.PNext != 0)
        node.PNext->PPrevious = node.PPrevious;
    if (node.PPrevious != 0)
        node.PPrevious->PNext = node.PNext;
    else if (cell.PFirstNode == &node)
        cell.PFirstNode = node.PNext;
    node.PPrevious = 0;
    node.PNext = 0;
    node.PCell = 0;
}

}''','The body does not read `this`.')
W('00637a10','NThingMap::CThingMapManager::RemoveThing(CTCMapwho& mapwho) -- takes the four corner nodes of a thing that is not local out of their cells',L('00637a10'),107,'CTHINGMAPMANAGER_PLACE_PASS27 MAP_VALIDATE CTHINGMAPMANAGER CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL CTCMAPWHO CTCMAPWHO_PASS22_SHARED_NODE CTCMAPWHO_SETINMAP '+TH,'engine/CThing.h engine/CThingMapManager.h engine/CTCMapwho.h','''namespace NThingMap {

void CThingMapManager::RemoveThing(CTCMapwho& mapwho)
{
    if (mapwho.ParentThing->IsLocal())
        return;
    if (mapwho.GetTLNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetTLNode().PCell, mapwho.GetTLNode());
    if (mapwho.GetTRNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetTRNode().PCell, mapwho.GetTRNode());
    if (mapwho.GetBRNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetBRNode().PCell, mapwho.GetBRNode());
    if (mapwho.GetBLNode().PCell)
        RemoveMapwhoNodeFromCell(*mapwho.GetBLNode().PCell, mapwho.GetBLNode());
    mapwho.SetInMap(false);
    --NoThings;
}

}''','Callees: CThing::IsLocal 0x004C7E30, RemoveMapwhoNodeFromCell 0x00637980.')
W('005191e0','NThingMap::CThingMapManager::CThingMapManager() -- no maps, no active maps','??0CThingMapManager@NThingMap@@QAE@XZ',79,'STLP_MAP CTHINGMAPMANAGER_PLACE_PASS27 MAP_VALIDATE CTHINGMAPMANAGER CTHINGMAPMANAGER_CTOR_DTOR','engine/CThingMapManager.h','''namespace NThingMap {

CThingMapManager::CThingMapManager()
{
}

}''','The class table 0x01244678 is written with it, and with the table the deleting destructor 0x0051A080, which is a row of this unit.')
IPV='CINTELLIGENTPOINTER STLP_COPY_NOINLINE '
IQ='BASE_OBJECT CTCBASE DEF_CLASS_BASE CCHARSTRING CWIDESTRING CTHING CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN CTCINVENTORYBASE CTCINVENTORYBASE_VTABLE CTCINVENTORYQUESTS_MEMBERS CTCINVENTORYQUESTS_QUESTLIST CTCINVENTORYQUESTS_GETQUESTPOSITIONANDREMOVEIT'
W('0061a2c0','CTCInventoryQuests::GetQuestPositionAndRemoveIt(long quest_def_index) -- takes the live quest with this definition out of the displayed quests; its place, or -1',L('0061a2c0'),153,IQ,'fable_string.h engine/CThing.h engine/CTCInventoryQuests.h','''long CTCInventoryQuests::GetQuestPositionAndRemoveIt(long quest_def_index)
{
    for (std::vector<CIntelligentPointer<CThing> >::iterator it = DisplayQuests.begin(); it != DisplayQuests.end(); ++it) {
        const CThing* quest = it->Get();
        if (quest && !quest->IsDead() && quest->GetDefGlobalIndex() == quest_def_index) {
            const long position = it - DisplayQuests.begin();
            DisplayQuests.erase(it);
            return position;
        }
    }
    return -1;
}''','Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, std::__copy 0x004AA610, the virtual destructor of the last pointer.')
W('0077d400','CTCHeroCentre::RemoveQuestCard(CThing* pThing) -- takes the live quest card out of the list',L('0077d400'),104,'BASE_OBJECT CTCBASE DEF_CLASS_BASE CCHARSTRING CTHING CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN CTCHEROCENTRE_CLASS','fable_string.h engine/CThing.h engine/CTCHeroCentre.h','''void CTCHeroCentre::RemoveQuestCard(CThing* pThing)
{
    for (std::vector<CIntelligentPointer<CThing> >::iterator it = QuestCards.begin(); it != QuestCards.end(); ++it) {
        const CThing* card = it->Get();
        if (card && !card->IsDead() && pThing == card) {
            QuestCards.erase(it);
            return;
        }
    }
}''','Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, std::__copy 0x004AA610, the virtual destructor of the last pointer.')
