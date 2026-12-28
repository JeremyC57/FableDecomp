import re,os
exec(open(os.environ['L']+'/v12/uc/mk1.py').read().split('for a,c,fn')[0])
h,b=head('00546320')
put('00546320',h,'''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C2DVECTOR
#include "engine/NUISystem_CComponentContainer.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/NUISystem_CManager.h"
#include "stlport/fable_map.h"

namespace NUISystem {
void CComponentContainer::AddTextLine(const CWideString& text, CRGBColour colour, unsigned long spriteIndex, long indent)
{
    CManager* manager = CManager::GetInstance();
    CCountedPointer<CComponent> textLine(manager->CreateComponent("UI_TEXT_INSIDE_CONTAINER_TEMPLATE", false));
    CText* textComponent = static_cast<CText*>(textLine.Get());
    C2DBoxF window(0.0f, 0.0f, (float)indent, 100.0f);
    if (indent != 0)
        textComponent->SetTextWindow(window);
    textComponent->SetValue(text, true, true);
    textComponent->GetStates()[0].Colour = colour;
    if (spriteIndex != 0) {
#pragma inline_depth(0)
        CCountedPointer<CComponent> sprite(manager->CreateComponent("UI_TEXT_SPRITE_CONTAINER_SPRITE", false));
#pragma inline_depth()
        CSprite* spriteComponent = static_cast<CSprite*>(sprite.Get());
        spriteComponent->SetGraphicIndex(spriteIndex);
        float x = (float)spriteComponent->GetWidth() + 4.0f;
        textLine->GetStates()[0].Position.X = x;
        textLine->GetStates()[0].Position.Y = 4.0f;
#pragma inline_depth(0)
        CCountedPointer<CComponent> container(manager->CreateComponent("UI_TEXT_SPRITE_CONTAINER", false));
#pragma inline_depth()
        container->AddChild(sprite);
        container->AddChild(textLine);
        AddChild(container);
    }
    else
        AddChild(textLine);
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's and the map's members are size-shaped in Fable.exe.
#pragma optimize("s", on)
''')
h,b=head('005cdd86'); i=b.index('std::vector<NUISystem::CComponent*> CTCInventoryStats::Create'); t=b[i:].rstrip()+'\n'
t=t.replace('NGameText::CDataBank* bank = CMainGameComponent::Get()->PTextBank.Data;','const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();').replace('bank->','bank.')
t=t.replace('HERO_EXPERIENCE_STAT_','HERO_STAT_'); t=t.replace('    ParentThing->GetInterface(&experience, 0x16);\n','    ParentThing->GetTC(TCI_INVENTORY_EXPERIENCE, &experience);\n').replace('    CTCHeroExperience* hero = ParentThing->GetTC<CTCHeroExperience>(0x68);','    CTCHeroExperience* hero;\n    ParentThing->GetTC(TCI_HERO_EXPERIENCE, &hero);').replace('hero->ExperiencePointsAvailableToSpend','hero->GetExperiencePointsAvailableToSpend()')
put('005cdd86',h,'''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_LEVELSLIDER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CDATABANK
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/C2DCoordI.h"
#include "engine/CRGBColour.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIState.h"
#include "fable_game_text_bank.h"
#include "fable_game.h"
#pragma optimize("s", on)

'''+t)
