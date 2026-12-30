import re
N='SCRATCH/lanes/CB3/nc6/';I=N+'../in/C_NCURE_6/src/'
END=''
SZ='#ifdef _MSC_VER\n#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)\n#endif\n'
def hd(r,pat):
    t=open(I+r+'.cpp').read();i=t.index(pat);return t[:i]
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
inc=lambda s:''.join('#include "%s"\n'%x for x in s.split())
def w(r,t):open(N+'t/'+r+'.cpp','w').write(t)
base='CVECTORMAP_LOWERBOUND_SPEED_OWNER TRADE_COMPONENT_QUERY_PASS33 CTHING_COMPONENT_QUERY_PASS27 CTCBASE CTHING CTHING_GETTC_EXPANDED STLP_BITSET_TEST_DECL CCHARSTRING CCLASS DEF_CLASS_BASE CINTELLIGENTPOINTER CTCVILLAGE '
# 0065c2d0
t=open(I+'0065c2d0.cpp').read();h=t[:t.index('#pragma optimize("y", off)')];
w('0065c2d0',h+D(base+'STLP_SET INVENTORY_ITER_CALL_PASS29 CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE CMAINGAMECOMPONENT CMAINGAMECOMPONENT_WORLD CWORLD PLAYER CTCHEROOPINIONDEEDLOG CTCHEROOPINIONDEEDLOG_DEEDS CTCVILLAGE_MIRROREDCRIMES CTCVILLAGE_CRIMES CTCVILLAGE_FINEDIALOGUE CTCVILLAGE_WITNESSEDCRIME')+inc('fable_string.h stlport/fable_map.h engine/CThing.h engine/CMainGameComponent.h engine/CWorld.h engine/CPlayer.h engine/CThingPlayerCreature.h engine/CTCHeroOpinionDeedLog.h engine/CTCVillage.h')+SZ+'''
void CTCVillage::ClearCrimes()
{
    CThing* hero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
'''+t[t.index('    if (hero) {\n'):t.index('\n// Copies:')].replace('TCI_HERO_OPINION_DEED_LOG, &log','&log')+END)
# 0065935e
t=open(I+'0065935e.cpp').read();h=t[:t.index('#include "fable_compiler.h"')]
b=t[t.index('void CTCVillage::OnHeroSlept()'):t.index('\n// Copies:')]
b='''void CTCVillage::OnHeroSlept()
{
    std::list<CIntelligentPointer<CThingAICreature> >::iterator it;
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        if (IS_THING_ALIVE(*it)) {
            CTCDrunkenness* drunkenness;
            if ((*it)->GetTC(&drunkenness))
                drunkenness->SetDrunkenness(0.0f);
        }
    }
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CTCScriptedControl* control;
        if ((*it)->GetTC(&control) && !control->IsActive())
            (*it)->ForceAIReset();
    }
    for (it = VillagePeople.begin(); it != VillagePeople.end(); ++it) {
        CTCScriptedControl* control;
        if ((*it)->GetTC(&control) && !control->IsActive() && (*it)->RequiresAutoPlacement())
            (*it)->InitCreaturePosition();
    }
    ResetCrier();
}
'''
w('0065935e',h+D(base+'STLP_LIST CTHINGAICREATURE_REQUIRESAUTOPLACEMENT CTCVILLAGE_RESETCRIER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_FORCEAIRESET_DECL CTHINGAICREATURE_INITCREATUREPOSITION CTCVILLAGE_ONHEROSLEPT GREETING_PASS23 CTCDRUNKENNESS_DRANKFRAMES')+inc('fable_string.h stlport/fable_containers.h engine/CThing.h engine/CThingAICreature.h engine/CIntelligentPointer.h engine/CTCDrunkenness.h engine/CTCScriptedControl.h engine/CTCVillage.h')+'template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004AB8F0\n'+SZ+'\n'+b+END)
# 00659295
t=open(I+'00659295.cpp').read();i=t.index('#include "fable_compiler.h"');j=t.index('class CTCBase;')
h=t[:i]+t[t.index('// CTCVillage::InitialiseToggle'):j]
w('00659295',h+D(base+'CTHINGPHYSICAL CTHINGGAMEOBJECT CTCLIGHT_ACTIVE_PASS27 CLIGHTDEF CTCVILLAGE_TOGGLETORCHTYPES')+inc('fable_string.h engine/CRGBColour.h engine/CThing.h engine/CThingObject.h engine/CTCLight.h engine/CTCVillage.h')+SZ+'''
void CTCVillage::InitialiseToggleTorchTypes(CThingObject& object)
{
    CTCLight* light;
    if (object.GetTC(&light))
        light->SetActive(!light->IsActive());
}
'''+END)
# 0065b0b4
t=open(I+'0065b0b4.cpp').read();h=t[t.index('// CTCVillage::OnKill()'):t.index('class CTCBase;')]
w('0065b0b4',h+D(base+'CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGPLAYERCREATURE CWORLD PLAYER CPLAYERMANAGER CGAMETIMEMANAGER_FULL CTCBASE_GETWORLD CWORLD_TYPED_MEMBERS CWORLD_GAMETIME SCOPED_PTR CTCVILLAGE_ONKILL CTCFINEDIALOGUE_RESET IS_THING_ALIVE IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER')+inc('fable_string.h engine/CThing.h engine/CWorld.h engine/CGameTimeManager.h engine/CPlayer.h engine/CPlayerManager.h engine/CThingPlayerCreature.h engine/CTCFineDialogue.h engine/ThingAlive.h engine/CTCVillage.h')+SZ+'''
void CTCVillage::OnKill()
{
    bool& paused = TimeIsPaused;
    if (paused) {
        paused = false;
        GetWorld().GetGameTimeManager().SetTimeAsStopped(false, TimeStopIndex);
    }
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCFineDialogue* dialogue;
    if (IS_THING_ALIVE(hero) && hero->GetTC(TCI_FINE_DIALOGUE, &dialogue))
        dialogue->Reset();
}
'''+END)
# 0065a8ee
t=open(I+'0065a8ee.cpp').read();tv=open('SCRATCH/wt_cb3_t/rebuild/src/compiled/00/65/CTCVillage_IsTimeToGoToTavern_0065aa6f.cpp').read()
h=t[t.index('// CTCVillage::IsTime'):t.index('#include "rebuild_abi.h"')]
b=t[t.index('bool CTCVillage::IsTimeToGoToSchool'):t.index('\n#ifdef _MSC_VER\n#pragma optimize("", on)')].replace('child->WorkBuilding.GetPItem()','child->GetWorkBuilding()').replace('child->GetTC(&member)','child->GetTC(TCI_VILLAGE_MEMBER, &member)').replace('world.PGameTimeManager_ptr->TimeStep','world.PeekGameTimeManager().GetDaySpeed()')
w('0065a8ee',h+D('CWORLD_GAMETIME SCOPED_PTR STLP_BITSET_TEST_DECL TRADE_COMPONENT_QUERY_PASS33 CTHING_COMPONENT_QUERY_PASS27 CVECTORMAP_LOWERBOUND_SPEED_OWNER')+tv[tv.index('#define FABLE_RETAIL_CTCBASE'):tv.index('bool CTCVillage::IsTime')].replace('CTCVILLAGE_TAVERNTIMES','CTCVILLAGE_SCHOOLTIMES').replace('#include "engine/CTCPhysicsBase.h"\n','').replace('#define FABLE_RETAIL_CTCPHYSICSBASE\n','')+SZ+'''
namespace NCreatureMode {
float FABLE_FASTCALL GetMovementSpeedFromAnimation(const CCharString& name, const CThingCreatureBase& creature,
                                                   const CMeshDataBank& bank);   // 0x00861C90
}

'''+b+END)
