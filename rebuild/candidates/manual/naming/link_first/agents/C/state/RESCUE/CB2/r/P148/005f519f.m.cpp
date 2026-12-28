// CTCInventoryAbilities::ConstructScreen(CComponent*) -- build the magic and expressions sections of the skills screen.
// Same-TU callees: complete magic and expressions builders keep the output counts local.
// Leaf: ?ConstructScreen@CTCInventoryAbilities@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Flags:
// Retail: 005f519f,2088 bytes,thiscall.
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes; likewise 0x00429160 = ReleaseData<CAction>, dtor jmp 0x00429B72). Header opt-in FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA.
// CActionParam ??_G copies (DEF49, R48-3): the FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 / FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR opt-in(s) define the derived dtor inline, as retail's
//   deleting destructors expand it (one CActionParam vftable store; 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD); this row's own code is unchanged.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CEXPRESSIONSUBDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_EXPRESSIONDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_EXPRESSION_NONCONST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_EXPRESSIONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SCREEN
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCHARSTRING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CExpressionSubDef.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CSpellContainerList.h"
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CHeroAbilityDef.h"

// Only declared: the vector<pair<long, long> > copies of this unit call the homes 0x00592D43 and 0x0059400C (bodies here would be differing copies).
namespace std {
template <> pair<long, long>* FABLE_FASTCALL __uninitialized_copy<pair<long, long>*, pair<long, long>*>(pair<long, long>*, pair<long, long>*, pair<long, long>*, const __false_type&);
template <> void vector<pair<long, long>, allocator<pair<long, long> > >::_M_insert_overflow(pair<long, long>*, const pair<long, long>&, const __false_type&, unsigned int, bool);
}
CWideString FABLE_FASTCALL GFIntToWideString(long value);
NUISystem::CComponent* CTCInventoryAbilities::ConstructScreen(NUISystem::CComponent* parent)
{
    const NGameText::CDataBank& textBank=PeekComponent().GetTextBank();
    NUISystem::CManager::GetInstance()->SetAbilitiesInventory(this);
    std::list<CWideString> titles;
    titles.push_back(textBank.GetTextBySymbol("TEXT_GUI_MAGIC"));
    titles.push_back(textBank.GetTextBySymbol("TEXT_GUI_EXPRESSIONS"));
    long expressionCount=0;
    long magicCount=0;
    NUISystem::CManager& ui=*NUISystem::CManager::GetInstance();
    NUISystem::CList* list=static_cast<NUISystem::CList*>(ui.CreateComponent("UI_SUB_LIST",false));
    CCountedPointer<NUISystem::CComponent> magic(GetMagicListUIComponent(magicCount,parent));
    CCountedPointer<NUISystem::CComponent> expressions(GetExpressionsListUIComponent(expressionCount,parent));
    CCountedPointer<NUISystem::CComponent> back(ui.CreateComponent("UI_BACK_FOR_LIST",false));
    CCountedPointer<NUISystem::CComponent> select(ui.CreateComponent("UI_SELECT_FOR_LIST",false));
    list->AddNonScrollingChild(back);
    list->AddNonScrollingChild(select);
    CCountedPointer<NUISystem::CComponent> title(ui.CreateComponent("UI_SKILLS_TITLE",false));
    CCharString titleName("SKILLS TITLE");
    title->SetName(titleName);
    list->AddNonScrollingChild(title);
    unsigned long itemCount=0;
    if(!magic.IsNull()) ++itemCount;
    if(!expressions.IsNull()) ++itemCount;
    list->InitialiseOffsets(itemCount);
    CWideString caption=textBank.GetTextBySymbol("TEXT_GUI_MENU_MAGIC");
    CCountedPointer<NUISystem::CComponent> magicEntry;
    if(magicCount>0) {
        caption+=CTCInventoryStats::GetXString();
        caption+=GFIntToWideString(magicCount);
    }
    if(!magic.IsNull()) {
        magicEntry.Reset(ui.CreateMenuEntryComponent(caption,0.0f,1.0f,"UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW",0.0f,CCharString(""),0.0f,CCharString("PC_BUTTON_BASTARD")));
        magicEntry->AddChild(magic);
    } else {
        magicEntry.Reset(ui.CreateMenuEntryComponent(caption,0.0f,1.0f,"UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW",0.0f,CCharString(""),0.0f,CCharString("PC_BUTTON_BASTARD")));
        magicEntry->MakeUnavailable();
    }
    CCountedPointer<NUISystem::CComponent> magicDescription(ui.CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF",false));
    NUISystem::CText* magicText=static_cast<NUISystem::CText*>(magicDescription.Get());
    magicText->SetValue(PeekComponent().GetTextBank().GetTextBySymbol("TEXT_GUI_MENUGUIDE_SKILLS_MAGIC"),true,true);
    magicEntry->AddChild(magicDescription);
    NUISystem::CViewport* viewport=static_cast<NUISystem::CViewport*>(parent->FindChild("UI_SCROLLING_VIEWPORT_TEXT_AREA"));
    viewport->AddFakeChild(magicDescription.Get());
    CCountedPointer<NUISystem::CComponent> subtitle(ui.CreateComponent("UI_ONE_OFF_SUBTITLE",false));
    static_cast<NUISystem::CText*>(subtitle.Get())->SetValue(caption,true,true);
    magicEntry->AddChild(subtitle);
    list->AddScrollingChildAndSetOffsets(magicEntry);
    CCountedPointer<NUISystem::CComponent> magicRing(ui.CreateComponent("UI_RING_PIC_SKILLS_MAGIC",false));
    magicEntry->AddChild(magicRing);
    caption=textBank.GetTextBySymbol("TEXT_GUI_MENU_EXPRESSIONS");
    if(expressionCount>0) {
        caption+=CTCInventoryStats::GetXString();
        caption+=GFIntToWideString(expressionCount);
    }
    CCountedPointer<NUISystem::CComponent> expressionEntry;
    if(!expressions.IsNull()) {
        expressionEntry.Reset(ui.CreateMenuEntryComponent(caption,25.0f,0.6666667f,"UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW",0.0f,CCharString(""),0.0f,CCharString("PC_BUTTON_BASTARD")));
        expressionEntry->AddChild(expressions);
    } else {
        expressionEntry.Reset(ui.CreateMenuEntryComponent(caption,25.0f,0.6666667f,"UI_WEAPON_MENU_ENTRY_TEMPLATE_NEW",0.0f,CCharString(""),0.0f,CCharString("PC_BUTTON_BASTARD")));
        expressionEntry->MakeUnavailable();
    }
    CCountedPointer<NUISystem::CComponent> expressionDescription(ui.CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF",false));
    NUISystem::CText* expressionText=static_cast<NUISystem::CText*>(expressionDescription.Get());
    expressionText->SetValue(PeekComponent().GetTextBank().GetTextBySymbol("TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS"),true,true);
    expressionEntry->AddChild(expressionDescription);
    viewport->AddFakeChild(expressionDescription.Get());
    subtitle.Reset(ui.CreateComponent("UI_ONE_OFF_SUBTITLE",false));
    static_cast<NUISystem::CText*>(subtitle.Get())->SetValue(caption,true,true);
    expressionEntry->AddChild(subtitle);
    list->AddScrollingChildAndSetOffsets(expressionEntry);
    CCountedPointer<NUISystem::CComponent> expressionRing(ui.CreateComponent("UI_RING_PIC_SKILLS_EXPRESSION",false));
    expressionEntry->AddChild(expressionRing);
    CCountedPointer<NUISystem::CComponent> button(ui.CreateComponent("UI_BACK_FOR_LIST",false));
    list->AddNonScrollingChild(button);
    button.Reset(ui.CreateComponent("UI_SELECT_FOR_LIST",false));
    list->AddNonScrollingChild(button);
    return list;
}

// Same-TU body reconstructed from the earlier 005f4c8f draft;

NUISystem::CComponent* CTCInventoryAbilities::GetExpressionsListUIComponent(long& count, NUISystem::CComponent* owner)
{
    NUISystem::CManager* ui = NUISystem::CManager::GetInstance();
    CTCInventory* inventory;
    if (!ParentThing->GetTC(&inventory))
        return 0;
    inventory->ItemsMenuEntries.clear();
    inventory->AssignedIcons.clear();

    // sort the carried items into the four expression categories by their expression def's type
    std::vector<std::pair<long, long> > allItems;
    std::vector<std::pair<long, long> > socialItems;
    std::vector<std::pair<long, long> > renownItems;
    std::vector<std::pair<long, long> > alignmentItems;
    std::vector<std::pair<long, long> > stealthItems;
    inventory->GetAllItems(allItems);
    count = 0;
    for (unsigned long i = 0; i < allItems.size(); ++i) {
        CDefPointer<const CThingBaseDef> itemDef;
        GetDefinitionManager().GetDef(allItems[i].first, &itemDef);
        CDefPointer<const CExpressionSubDef> expressionSubDef;
        CDefPointer<const CExpressionDef> expressionDef;
        if (itemDef->GetSubDef(&expressionSubDef)) {
            if (GetDefinitionManager().GetDef(expressionSubDef->ExpressionDef, &expressionDef)) {
                switch (expressionDef->ExpressionType) {
                case EXPRESSION_INVENTORY_TYPE_SOCIAL:    socialItems.push_back(allItems[i]);    break;
                case EXPRESSION_INVENTORY_TYPE_RENOWN:    renownItems.push_back(allItems[i]);    break;
                case EXPRESSION_INVENTORY_TYPE_ALIGNMENT: alignmentItems.push_back(allItems[i]); break;
                case EXPRESSION_INVENTORY_TYPE_STEALTH:   stealthItems.push_back(allItems[i]);   break;
                default:                                  socialItems.push_back(allItems[i]);    break;
                }
                ++count;
            }
        }
    }

    // the sub list: back / select / title headers and the four category entries
    NUISystem::CList* subList = static_cast<NUISystem::CList*>(ui->CreateComponent("UI_SUB_LIST", false));
    {   // the headers and the category title live in this block only: their frame slots reuse the sorting loop's
        // (retail select [ebp-0Ch] over the item def, title [ebp-14h] over the index, the title text in count's slot [ebp+8])
        CCountedPointer<NUISystem::CComponent> back(ui->CreateComponent("UI_BACK_FOR_LIST", false));
        CCountedPointer<NUISystem::CComponent> select(ui->CreateComponent("UI_SELECT_FOR_LIST", false));
        subList->AddNonScrollingChild(back);
        subList->AddNonScrollingChild(select);
        CCountedPointer<NUISystem::CComponent> title(ui->CreateComponent("UI_EXPRESSIONS_TITLE", false));
        title->SetName(TITLE_NAME);
        subList->AddNonScrollingChild(title);
        subList->InitialiseOffsets(4);

        const NGameText::CDataBank& textBank = PeekComponent().GetTextBank();
        CWideString categoryTitle;
        categoryTitle = textBank.GetTextBySymbol("TEXT_GUI_MENU_SOCIAL");
        ConstructExpressionCategoryList(categoryTitle, subList, socialItems, owner, "UI_RING_PIC_EXPR_SOCIAL", "TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS_SOCIAL");
        categoryTitle = textBank.GetTextBySymbol("TEXT_GUI_MENU_RENOWN");
        ConstructExpressionCategoryList(categoryTitle, subList, renownItems, owner, "UI_RING_PIC_EXPR_RENOWN", "TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS_RENOWN");
        categoryTitle = textBank.GetTextBySymbol("TEXT_GUI_MENU_ALIGNMENT");
        ConstructExpressionCategoryList(categoryTitle, subList, alignmentItems, owner, "UI_RING_PIC_EXPR_ALIGNMENT", "TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS_ALIGNMENT");
        categoryTitle = textBank.GetTextBySymbol("TEXT_GUI_MENU_STEALTH");
        ConstructExpressionCategoryList(categoryTitle, subList, stealthItems, owner, "UI_RING_PIC_EXPR_STEALTH", "TEXT_GUI_MENUGUIDE_SKILLS_EXPRESSIONS_STEALTH");
    }
    return subList;
}

// Same-TU magic builder: complete retail phases, with original data types and shared UI/container models.



NUISystem::CComponent* CTCInventoryAbilities::GetMagicListUIComponent(long& count, NUISystem::CComponent* parent)
{
    const NGameText::CDataBank& bank = PeekComponent().GetTextBank();
    std::list<EHeroAbility> owned;
    NUISystem::CManager* ui = NUISystem::CManager::GetInstance();
    const CDefPointer<const NUISystem::CUIMiscThingsDef> misc = GetMiscThingsDef();
    for (long n = 1; n < 20; ++n)
        if (Abilities[n].first >= 0)
            owned.push_back(static_cast<EHeroAbility>(n));
    AssignedAbilities.clear();
    AssignedAbilitiesSave.clear();
    unsigned long received = ReceivedAbilityOrder.size() <= misc->TotalSpellsInPalettes ? ReceivedAbilityOrder.size() : misc->TotalSpellsInPalettes;
    for (unsigned long n = 0; n < received; ++n) {
        AssignedAbilities.push_back(ReceivedAbilityOrder[n]);
        AssignedAbilitiesSave.push_back(ReceivedAbilityOrder[n]);
    }
    unsigned long assigned = AssignedAbilities.size();
    if (assigned < misc->TotalSpellsInPalettes) {
        for (unsigned long n = 0; n < misc->TotalSpellsInPalettes - assigned; ++n) {
            EHeroAbility empty = static_cast<EHeroAbility>(0);
            EHeroAbility savedEmpty = static_cast<EHeroAbility>(0);
            AssignedAbilities.push_back(empty);
            AssignedAbilitiesSave.push_back(savedEmpty);
        }
    }
    for (unsigned long n = 0; n < AssignedAbilities.size() && n < AssignedAbilitiesSave.size(); ++n) {
        if (n % misc->TotalSpellsInContainer == 1 && n < AssignedAbilities.size() - 1 && n < AssignedAbilitiesSave.size() - 1) {
            EHeroAbility swapped = AssignedAbilities[n];
            AssignedAbilities[n] = AssignedAbilities[n + 1];
            AssignedAbilities[n + 1] = swapped;
            swapped = AssignedAbilitiesSave[n];
            AssignedAbilitiesSave[n] = AssignedAbilitiesSave[n + 1];
            AssignedAbilitiesSave[n + 1] = swapped;
        }
    }
    CCountedPointer<NUISystem::CComponent> palette(ui->CreateComponent("UI_SPELL_CONTAINER_LIST_TEMPLATE", false));
    CCountedPointer<NUISystem::CComponent> container(ui->CreateComponent("UI_SPELL_CONTAINER_TEMPLATE", false));
    CCountedPointer<NUISystem::CComponent> selection(ui->CreateComponent("UI_SPELL_SELECTION_TEMPLATE", false));
    CCountedPointer<NUISystem::CComponent> indication(ui->CreateComponent("UI_UNSELECT_FOR_MAGIC_ASSIGNMENT_LIST", false));
    NUISystem::CSpellContainerList* paletteList = static_cast<NUISystem::CSpellContainerList*>(palette.Get());
    paletteList->InitialiseOffsets(AssignedAbilities.size() / misc->TotalSpellsInContainer + 1);
    paletteList->AddSpellSelectionChild(selection);
    paletteList->AddSpellIndicationChild(indication);
    NUISystem::CSpellContainer* spellContainer = static_cast<NUISystem::CSpellContainer*>(container.Get());
    spellContainer->SetEmptySlotDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("UI_SPELL_EMPTY_TEMPLATE"));
    std::vector<EHeroAbility> reordered(AssignedAbilities.size());
    for (unsigned long n = 0; n < AssignedAbilities.size(); ++n)
        reordered[AssignedAbilities.size() - (n / misc->TotalSpellsInContainer + 1) * misc->TotalSpellsInContainer + n % misc->TotalSpellsInContainer] = AssignedAbilities[n];
    for (unsigned long n = 0; n < reordered.size(); ++n) {
        if (n % misc->TotalSpellsInContainer == 0 && n != 0) {
            paletteList->AddChildAndSetOffsets(container);
            container.Reset(ui->CreateComponent("UI_SPELL_CONTAINER_TEMPLATE", false));
            spellContainer = static_cast<NUISystem::CSpellContainer*>(container.Get());
            spellContainer->SetEmptySlotDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("UI_SPELL_EMPTY_TEMPLATE"));
        }
        CCountedPointer<NUISystem::CComponent> spell;
        if (reordered[n] != static_cast<EHeroAbility>(0)) {
            spell.Reset(ui->CreateComponent("UI_SPELL_TEMPLATE", false));
            static_cast<NUISystem::CSprite*>(spell.Get())->SetGraphicIndex(Abilities[reordered[n]].second->IconGraphicIndex);
        } else
            spell.Reset(ui->CreateComponent("UI_SPELL_EMPTY_TEMPLATE", false));
        // through the named container pointer: retail 0x005EF489 `mov ecx,[ebp+68h]` (spellContainer's frame word), not container.Get()
        spellContainer->AddChildAndSetOffsets(spell);
    }
    paletteList->AddChildAndSetOffsets(container);
    CCountedPointer<NUISystem::CComponent> actions(NUISystem::CManager::GetInstance()->CreateComponent("UI_LIST_MAGIC_ACTIONS", false));
    NUISystem::CComponent* assignment = actions->FindChild("UI_MENU_ENTRY_MAGIC_ACTION_ASSIGN");
    CCountedPointer<NUISystem::CAction> exclusive(new NUISystem::CAction);
    exclusive->ActionType = NUISystem::UI_ACTION_TYPE_GIVE_EXCLUSIVE_INPUT;
    CCountedPointer<NUISystem::CAction> show(new NUISystem::CAction);
    show->ActionType = NUISystem::UI_ACTION_TYPE_SHOW_SPELL_SELECTION;
    CCountedPointer<NUISystem::CAction> set(new NUISystem::CAction);
    set->ActionType = NUISystem::UI_ACTION_TYPE_SET_SPELL_TO_ASSIGN;
    assignment->AddAction(exclusive);
    assignment->AddAction(show);
    assignment->AddAction(set);
    CategoriesLists.clear();
    unsigned long surroundCount = 0, physicalCount = 0, attackCount = 0;
    for (std::list<EHeroAbility>::iterator it = owned.begin(); it != owned.end(); ++it) {
        EUISpellCategory category = GetCategory(*it);
        if (category == SPELL_CATEGORY_SURROUND) ++surroundCount;
        if (category == SPELL_CATEGORY_PHYSICAL) ++physicalCount;
        if (category == SPELL_CATEGORY_ATTACK) ++attackCount;
    }
    if (surroundCount) {
        NUISystem::CList* list = static_cast<NUISystem::CList*>(ui->CreateComponent("UI_SUB_LIST", false));
        list->InitialiseOffsets(surroundCount);
        CCountedPointer<NUISystem::CComponent> ring(ui->CreateComponent("UI_RING_PIC_SPELL_ASSIGNMENT", false));
        list->AddNonScrollingChild(ring);
        CCountedPointer<NUISystem::CComponent> title(ui->CreateComponent("UI_SURROUND_CATEGORIES_TITLE", false));
        list->AddNonScrollingChild(title);
        CCountedPointer<NUISystem::CComponent> button(ui->CreateComponent("UI_BACK_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        button.Reset(ui->CreateComponent("UI_SELECT_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        CategoriesLists[SPELL_CATEGORY_SURROUND] = list;
    }
    if (attackCount) {
        NUISystem::CList* list = static_cast<NUISystem::CList*>(ui->CreateComponent("UI_SUB_LIST", false));
        list->InitialiseOffsets(attackCount);
        CCountedPointer<NUISystem::CComponent> ring(ui->CreateComponent("UI_RING_PIC_SPELL_ASSIGNMENT", false));
        list->AddNonScrollingChild(ring);
        CCountedPointer<NUISystem::CComponent> title(ui->CreateComponent("UI_ATTACK_CATEGORIES_TITLE", false));
        list->AddNonScrollingChild(title);
        CCountedPointer<NUISystem::CComponent> button(ui->CreateComponent("UI_BACK_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        button.Reset(ui->CreateComponent("UI_SELECT_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        CategoriesLists[SPELL_CATEGORY_ATTACK] = list;
    }
    if (physicalCount) {
        NUISystem::CList* list = static_cast<NUISystem::CList*>(ui->CreateComponent("UI_SUB_LIST", false));
        list->InitialiseOffsets(physicalCount);
        CCountedPointer<NUISystem::CComponent> ring(ui->CreateComponent("UI_RING_PIC_SPELL_ASSIGNMENT", false));
        list->AddNonScrollingChild(ring);
        CCountedPointer<NUISystem::CComponent> title(ui->CreateComponent("UI_PHYSICAL_CATEGORIES_TITLE", false));
        list->AddNonScrollingChild(title);
        CCountedPointer<NUISystem::CComponent> button(ui->CreateComponent("UI_BACK_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        button.Reset(ui->CreateComponent("UI_SELECT_FOR_LIST", false));
        list->AddNonScrollingChild(button);
        CategoriesLists[SPELL_CATEGORY_PHYSICAL] = list;
    }
    count = attackCount + physicalCount + surroundCount;
    NUISystem::CComponent* root = ui->CreateComponent("UI_MAGIC_CATEGORIES", false);
    NUISystem::CViewport* viewport = static_cast<NUISystem::CViewport*>(parent->FindChild("UI_SCROLLING_VIEWPORT_TEXT_AREA"));
    if (viewport) {
        if (NUISystem::CComponent* description = root->FindChild("UI_ATTACK_SPELLS_DESC"))
            viewport->AddFakeChild(description);
        if (NUISystem::CComponent* description = root->FindChild("UI_PHYSICAL_SPELLS_DESC"))
            viewport->AddFakeChild(description);
        if (NUISystem::CComponent* description = root->FindChild("UI_SURROUND_SPELLS_DESC"))
            viewport->AddFakeChild(description);
    }
    UnassignedIcons.clear();
    AbilitiesMenuEntries.clear();
    for (std::list<EHeroAbility>::iterator it = owned.begin(); it != owned.end(); ++it) {
        CWideString caption;
        CWideString displayName;
        CTCInventoryExperience* experience;
        if (ParentThing->GetTC(static_cast<ETCInterfaceType>(22), &experience)) {
            caption = displayName = experience->GetExperienceAbilityName(*it);
            caption += misc->SpaceSeparator;
            caption += GFIntToWideString(GetAbilityLevel(*it) + 1);
            displayName += CWideString(L" - ") + bank.GetTextBySymbol("TEXT_GUI_MENU_LEVEL") + CWideString(L" ");
            displayName += GFIntToWideString(GetAbilityLevel(*it) + 1);
        }
        CCountedPointer<NUISystem::CComponent> entry(ui->CreateMenuEntryComponent(caption, 0.0f, 1.0f, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
        AbilitiesMenuEntries[*it] = entry.Get();
        if (std::find(AssignedAbilities.begin(), AssignedAbilities.end(), *it) == AssignedAbilities.end()) {
            CCountedPointer<NUISystem::CComponent> icon(ui->CreateComponent("UI_UNASSIGNED_SPELL_ICON", false));
            entry->AddChild(icon);
            UnassignedIcons[*it] = icon.Get();
        }
        CCountedPointer<NUISystem::CMenuEntry> menuEntry;
        menuEntry.SetStaticCast(entry);
        entry->AddChild(palette);
        menuEntry->AddUIActionParam(new NUISystem::CActionParamSLONG(*it));
        menuEntry->AddUIActionParam(new NUISystem::CActionParamULONG(Abilities[*it].second->IconGraphicIndex));
        menuEntry->AddUIActionParam(palette.Get());
        CCountedPointer<NUISystem::CComponent> name(ui->CreateComponent("UI_TEXT_TRADE_NAME_TEMPLATE_NEW", false));
        CCountedPointer<NUISystem::CText> text;
        text.SetStaticCast(name);
        text->SetValue(displayName, true, true);
        entry->AddChild(name);
        CCountedPointer<NUISystem::CComponent> icon(ui->CreateComponent("UI_ICON_TRADE_TEMPLATE", false));
        if (icon->GetType() == static_cast<NUISystem::EType>(0))
            static_cast<NUISystem::CSprite*>(icon.Get())->SetGraphicIndex(Abilities[*it].second->IconGraphicIndex);
        entry->AddChild(icon);
        entry->AddChild(actions);
        CCountedPointer<NUISystem::CComponent> description(ui->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW", false));
        NUISystem::CText* descriptionText = static_cast<NUISystem::CText*>(description.Get());
        descriptionText->SetValue(GetAbilityPDef(*it)->LevDescription[GetAbilityLevel(*it)], L"", true);
        entry->AddChild(description);
        if (viewport)
            viewport->AddFakeChild(description.Get());
        static_cast<NUISystem::CList*>(CategoriesLists[GetCategory(*it)])->AddScrollingChildAndSetOffsets(entry);
    }
    {
        std::map<EUISpellCategory, NUISystem::CComponent*>::iterator found = CategoriesLists.find(SPELL_CATEGORY_ATTACK);
        if (found != CategoriesLists.end()) {
            CCountedPointer<NUISystem::CComponent> children(found->second);
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_ATTACK, root);
            menu->AddChild(children);
            NUISystem::CText* title = static_cast<NUISystem::CText*>(menu->FindFirstChildOfTypeNonRecursive(static_cast<NUISystem::EType>(6)));
            if (title)
                title->SetValue(title->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(attackCount), true, true);
            NUISystem::CText* subtitle = static_cast<NUISystem::CText*>(menu->FindChild("UI_ATTACK_SUBTITLE"));
            if (subtitle)
                subtitle->SetValue(subtitle->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(attackCount), true, true);
        } else {
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_ATTACK, root);
            menu->MakeUnavailable();
            NUISystem::CComponent* arrow = menu->FindChild("UI_SELECTION_ARROW_RIGHT");
            if (arrow) {
                NUISystem::CDeletion deletion;
                deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                arrow->SetDeletion(deletion);
            }
        }
    }
    {
        std::map<EUISpellCategory, NUISystem::CComponent*>::iterator found = CategoriesLists.find(SPELL_CATEGORY_SURROUND);
        if (found != CategoriesLists.end()) {
            CCountedPointer<NUISystem::CComponent> children(found->second);
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_SURROUND, root);
            menu->AddChild(children);
            NUISystem::CText* title = static_cast<NUISystem::CText*>(menu->FindFirstChildOfTypeNonRecursive(static_cast<NUISystem::EType>(6)));
            if (title)
                title->SetValue(title->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(surroundCount), true, true);
            NUISystem::CText* subtitle = static_cast<NUISystem::CText*>(menu->FindChild("UI_SURROUND_SUBTITLE"));
            if (subtitle)
                subtitle->SetValue(subtitle->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(surroundCount), true, true);
        } else {
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_SURROUND, root);
            menu->MakeUnavailable();
            NUISystem::CComponent* arrow = menu->FindChild("UI_SELECTION_ARROW_RIGHT");
            if (arrow) {
                NUISystem::CDeletion deletion;
                deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                arrow->SetDeletion(deletion);
            }
        }
    }
    {
        std::map<EUISpellCategory, NUISystem::CComponent*>::iterator found = CategoriesLists.find(SPELL_CATEGORY_PHYSICAL);
        if (found != CategoriesLists.end()) {
            CCountedPointer<NUISystem::CComponent> children(found->second);
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_PHYSICAL, root);
            menu->AddChild(children);
            NUISystem::CText* title = static_cast<NUISystem::CText*>(menu->FindFirstChildOfTypeNonRecursive(static_cast<NUISystem::EType>(6)));
            if (title)
                title->SetValue(title->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(physicalCount), true, true);
            NUISystem::CText* subtitle = static_cast<NUISystem::CText*>(menu->FindChild("UI_PHYSICAL_SUBTITLE"));
            if (subtitle)
                subtitle->SetValue(subtitle->GetValue() + CTCInventoryStats::GetXString() + GFIntToWideString(physicalCount), true, true);
        } else {
            NUISystem::CComponent* menu = GetMenuEntryFromCategory(SPELL_CATEGORY_PHYSICAL, root);
            menu->MakeUnavailable();
            NUISystem::CComponent* arrow = menu->FindChild("UI_SELECTION_ARROW_RIGHT");
            if (arrow) {
                NUISystem::CDeletion deletion;
                deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                arrow->SetDeletion(deletion);
            }
        }
    }
    return root;
}