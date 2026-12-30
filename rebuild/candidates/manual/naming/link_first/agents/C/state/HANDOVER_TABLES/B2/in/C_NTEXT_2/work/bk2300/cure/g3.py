import re
D='SCRATCH/lanes/CD2/tree/rebuild/src/compiled/00/68/CInputProcessInventoryMapScreen_ProcessInput_0068ae30.cpp'
t=open(D).read().replace('\r\n','\n'); d=t[t.index('#define FABLE_RETAIL_INPUTPROCESS\n'):]; pre,body=d[:d.index('void CInputProcess')],d[d.index('void CInputProcess'):]
def w(r,s): open(r+'.cpp','w').write(s)
def head(c,h): return h.lstrip('\n')+pre.replace('CInputProcessInventoryMapScreen',c)
T='CInputProcessInventoryExperienceScreen'
b=body.replace('CInputProcessInventoryMapScreen',T)
L='''        else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
        else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event))
            NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
        else
'''
N='''        else if (IsEventGameAction(GAME_ACTION_INVENTORY_LEFT, event)) {
            if (!NUISystem::CManager::GetInstance()->IsExclusivelyObserved())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_BACK);
        } else if (IsEventGameAction(GAME_ACTION_INVENTORY_RIGHT, event)) {
            if (!NUISystem::CManager::GetInstance()->IsExclusivelyObserved())
                NUISystem::CManager::GetInstance()->SetEvent(NUISystem::UI_EVENT_SELECT);
        } else
'''
assert b.count(L)==1; b=b.replace(L,N)
C='            CGameEvent closeEvent(0x1b);\n'; assert b.count(C)==1
b=b.replace(C,'            if (NUISystem::CManager::GetInstance()->IsExclusivelyObserved())\n                return;\n'+C)
CAL='''// Callees: CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), the event queries of
//   CInputProcessGameBase 0x00687A90 0x00687BD0 0x00687B30 0x00687CF0, NUISystem::CManager::GetInstance 0x0041E5F2 and ScrollMenu 0x0041DA2D,
//   CPlayerManager::GetMainPlayerNumber 0x00449700, CMainGameComponent::AddGameEvent 0x0041649C, CTCInventoryMap::PanMap 0x005FB140,
//   CInputEvent::GetMouseWheelMovement 0x00A03BB0, floor(float) 0x00689370, CProcessedInput::SetAsPerformedEvent 0x00A0D390.
'''
w('0068b2e0',head(T,'''
// CInputProcessInventoryExperienceScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- turns the menu actions into events of the user interface, closes the inventory, zooms and moves the map
// Leaf: ?ProcessInput@CInputProcessInventoryExperienceScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0068B2E0, `ret 8`; class table 0x012377D4 slot 4.
'''+CAL)+b)
T='CInputProcessInventoryTradeScreen'
b=body.replace('CInputProcessInventoryMapScreen',T).replace('    CTCInventoryMap* map = 0;\n','    GetPInventory();                               // slot 9, the result is not used\n    CTCInventoryMap* map = 0;\n')
w('0068b7c0',head(T,'''
// CInputProcessInventoryTradeScreen::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- turns the menu actions into events of the user interface, closes the inventory, zooms and moves the map
// Leaf: ?ProcessInput@CInputProcessInventoryTradeScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0068B7C0, 1111 bytes, `ret 8`; slot 4 of the class table.
'''+CAL)+b)
s=open('../src/00691130.cpp').read(); s=s[s.index('void CInputProcessQuestCompletionUI::ProcessInput'):]
EV={'0x1a':'LEFT_MOUSE_CLICK','5':'BACK','6':'RIGHT_STICK_UP','7':'RIGHT_STICK_DOWN','0x1c':'LEFT_MOUSE_RELEASE','0x1d':'RIGHT_MOUSE_RELEASE','0x1f':'LEFT_MOUSE_HELD','0x20':'RIGHT_MOUSE_HELD','0x19':'MOUSE_MOVEMENT'}
s=re.sub(r'SendEvent\((\w+)\)',lambda m:'SetEvent(NUISystem::UI_EVENT_%s)'%EV[m[1]],s)
a='''    CThing* hero = MyPlayer->GetPControlledCreature();
    if (!hero->HasTC(0xfc))
        return;
    CTCQuestCompletionUI* ui = hero->GetTC(0xfc);
    if (!ui->Active || ui->Closing)
        return;
'''
assert s.count(a)==1
s=s.replace(a,'''    CTCQuestCompletionUI* ui;
    if (!MyPlayer->GetPControlledCreature()->GetTC(&ui))
        return;
    if (!ui->IsActive() || ui->IsQuitting())
        return;
''').replace('ui->State == 0 || ui->State == 1','ui->GetCompletion() == CTCQuestCompletionUI::QUEST_START || ui->GetCompletion() == CTCQuestCompletionUI::QUEST_SUCCESS').replace('CMousePosition position = GetMousePosition(event)','C2DVector position = GetMouseMovement(event)').replace('SetMousePosition','SetMouseMovement')
p=pre.replace('CInputProcessInventoryMapScreen','CInputProcessQuestCompletionUI').replace('#include "engine/CTCInventoryMap.h"','#include "engine/CTCQuestCompletionUI.h"').replace('#define FABLE_RETAIL_INPUT_PAN_MAP_PASS33\n','').replace('#define FABLE_RETAIL_CTCINVENTORYMAP_STATGETINTERFACETYPE\n','#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE\n#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DEACTIVATE\n')
w('00691130','''// CInputProcessQuestCompletionUI::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- while the quest screen of the hero is open, its actions become events of the user interface or close it
// Leaf: ?ProcessInput@CInputProcessQuestCompletionUI@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00691130, 755 bytes, `ret 8`; class table 0x01237E00 slot 4.
// Callees: CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), the event queries of
//   CInputProcessGameBase 0x00687A90 0x00687BD0 0x00687B30 0x00687CF0, NUISystem::CManager::GetInstance 0x0041E5F2 and ScrollMenu 0x0041DA2D,
//   CTCQuestCompletionUI::Deactivate 0x005E3DF0, CInputEvent::GetMouseWheelMovement 0x00A03BB0, floor(float) 0x00689370,
//   CProcessedInput::SetAsPerformedEvent 0x00A0D390.
'''+p+s)
