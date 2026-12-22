// CWorld::DisplayCollectableRentInformation() -- total the collectable and maximum rent over every buyable house that
// Leaf: ?DisplayCollectableRentInformation@CWorld@@QBEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_UPDATEREGIONLOAD_CALLEES
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_COLLECTABLERENT
#define FABLE_RETAIL_CTCREGIONDISPLAY
#define FABLE_RETAIL_REGION_DRAW_PASS29
#define FABLE_RETAIL_CTCREGIONDISPLAY_SETCURRENTAREANAMEEXTRA
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
#define FABLE_RETAIL_NGAMETEXT_CONSTRUCTSTRING_LONGS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CTCRegionDisplay.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"

void CWorld::DisplayCollectableRentInformation() const
{
    std::vector<const CThingBuilding*> houses;
    PeekThingSearchTools().GetAllLeafThings<const CThingBuilding>(CThingFilter_HasTC(TCI_BUYABLE_HOUSE), houses);
    unsigned int count = houses.size();
    long collectable_rent = 0;
    long max_rent = 0;
    for (unsigned int i = 0; i < count; ++i) {
        const CTCBuyableHouse* house;
        houses[i]->PeekTC(&house);
        if (house->GetRented()) {
            collectable_rent += house->GetCurrentCollectableRentValue();
            max_rent += house->GetMaxCollectableRentValue();
        }
    }
    if (collectable_rent > 0) {
        CThing* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE(hero)) {
            CTCRegionDisplay* display;
            if (hero->GetTC(&display) && display) {
                CWideString text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_COLLECTABLE_RENT");
                NGameText::ConstructString(text, collectable_rent, max_rent);
                display->SetCurrentAreaNameExtra(text);
            }
        }
    }
}
