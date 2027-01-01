"""w12/d10.py : 00625ed0 on the shared classes"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
t=get('00625ed0')
i=t.index('enum EPlayerMode;'); head=t[:i]
a=t.index('// The tree\'s clear: STLport 4.6.2'); b=t.index('struct CTC11'); clear=t[a:b]
SW='''FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CWIDESTRING FABLE_RETAIL_CCOUNTEDPOINTER FABLE_RETAIL_CTCBASE FABLE_RETAIL_CTHING FABLE_RETAIL_CTHING_GETTC_EXPANDED
FABLE_RETAIL_CTCINVENTORY FABLE_RETAIL_CTCINVENTORY_QUICKACCESS FABLE_RETAIL_CTCINVENTORYBASE FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CCLASS FABLE_RETAIL_CDEFSTRINGTABLE FABLE_RETAIL_CMAINGAMECOMPONENT FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD FABLE_RETAIL_CWORLD FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
FABLE_RETAIL_CLIST FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW FABLE_RETAIL_STLP_MAP FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY FABLE_RETAIL_STLP_LIST FABLE_RETAIL_PLAYER FABLE_RETAIL_PLAYER_REMOVEMODE FABLE_RETAIL_CPLAYERGUI FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27 FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26 FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER FABLE_RETAIL_MINION_INTERACTION_UPDATE_PASS29 FABLE_RETAIL_STLP_BITSET_TEST_SPEED_OWNER_PASS27 FABLE_RETAIL_CMANAGER FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE FABLE_RETAIL_STLP_TREE_CLEAR_INLINE_X'''.split()[:-1]
INC='''fable_compiler.h fable_string.h engine/CCountedPointer.h engine/ETCInterfaceType.h engine/CTCBase.h engine/CThing.h engine/CTCInventory.h engine/CTCQuickAccessMenu.h engine/CTCQuestCompletionUI.h
engine/NUISystem_CManager.h engine/NUISystem_CUIMiscThingsDef.h engine/NUISystem_CList.h engine/CWorld.h engine/CMainGameComponent.h engine/CPlayer.h engine/CPlayerManager.h engine/CPlayerGui.h'''.split()
body='''void CTCQuickAccessMenu::GlobalUpdate(bool)
{
    if (Quitting) {
        for (unsigned long i = 0; i < Components.size(); ++i)
            delete Components[i];
        Components.clear();
        NUISystem::CManager::GetInstance()->ClearObservers();
        NUISystem::CManager::GetInstance()->ClearActionParams();
        NUISystem::CList::GetPreviousSelected().clear();
        NUISystem::CManager::GetInstance()->ClearBastardChild();
        Active = false;
        Quitting = false;
        GetPlayerManager().GetMainPlayer().RemoveMode(PLAYER_MODE_QUICK_ACCESS_MENU);
        CTCInventory* ptc_inventory = 0;
        GetParentThing().GetTC(&ptc_inventory);
        ptc_inventory->GetItemsMenuEntries().clear();
        ptc_inventory->GetAssignedIcons().clear();
        NUISystem::CManager::GetInstance()->PlaySoundW(NUISystem::CManager::GetInstance()->GetMiscThingsDef()->SoundExit, 1);
        CPlayerGui::Get().SetSpecialAbilityButtonsAsDisplaying(false, true);
        return;
    }
    if (Active) {
        if (CMainGameComponent::Get()->GetWorld().IsPerformingRegionLoad())
            Quitting = true;
        CTCQuestCompletionUI* ptc_quest_completion_ui;
        GetParentThing().GetTC(&ptc_quest_completion_ui);
        if (ptc_quest_completion_ui && ptc_quest_completion_ui->IsActive())
            Quitting = true;
    }
}
'''
def cut(h,*ls):
    for a,n in ls:
        i=h.index(a); j=i
        for _ in range(n): j=h.index('\n',j)+1
        h=h[:i]+h[j:]
    return h
head=cut(head,('// Plan phase 5 (',1),('// Plan phase 2 (',1),('// Naming wave 18: the global stand-in g_pPlayerGui',2),('// Naming wave 18: the global stand-in g_pEngine',2),('// Layout: Ego_r.pdb CTCQuickAccessMenu as in',2),('// DEF55 (PRIORITY def53',6),('// Name fix (agentNF5',1))
head=head.replace('// Globals: the quick-access node list @ 0x013B8A98 (an STLport list whose node allocator frees with the CRT free),','// Globals: NUISystem::CList::GPreviousSelected @ 0x013B8A98 (protected static, std::list<CList*>; all three PDBs),')
head+='''// Port (C_ONE_12D): all classes are the shared ones (CTCQuickAccessMenu, CTCInventory, CTCQuestCompletionUI, CWorld, NUISystem::CManager / CList);
//   the bytes are unchanged. Calls by their own names: CManager::ClearObservers / ClearActionParams / ClearBastardChild / PlaySoundW(SoundExit),
//   CWorld::IsPerformingRegionLoad (expanded), CThing::GetTC for TCI_INVENTORY (0x11) and TCI_QUEST_COMPLETION_UI (0xfc).
'''
out('00625ed0',head+'\n'.join('#define '+s for s in SW)+'\n'+'\n'.join('#include "%s"'%x for x in INC)+'\n\n'+clear+body+'''
#ifdef _MSC_VER
#pragma optimize("s", on)                              // the template members that nothing calls here are size code in Fable.exe
#endif
''')
