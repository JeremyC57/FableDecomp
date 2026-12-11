// Leaf: ?UpdateHighlightedCard@CTCTavernGameCardBase@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_UPDATEAI_VECTOR_SUB_PASS29
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_XY_GROUP
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_PUBLIC_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_GETTC_ASSERT_ID_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HIGHLIGHT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARD_HIGHLIGHT_UPDATE_PASS32
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_TYPENAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameCardBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

inline void CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* pdef)
{
    CDefPointer<const CTavernGameCardBaseDef> new_pdef;
    if (!GetParentThing().PeekBaseDef().GetSubDef(&new_pdef))
        FABLE_RETAIL_ASSERT(false);
    *pdef = new_pdef;
}

void CTCTavernGameCardBase::UpdateHighlightedCard()
{
    C3DVector relative_pos = Pointer->GetPos() - GamePositionPos;
    float pointer_x = GamePositionRHSet.GetRight().Dot(relative_pos);
    float pointer_y = GamePositionRHSet.GetForward().Dot(relative_pos);
    CDefPointer<const CTavernGameCardBaseDef> pdef;
    GetCardDef(&pdef);
    float half_card_width = pdef->CardWidth * 0.5f;
    float half_card_height = pdef->CardHeight * 0.5f;
    CCard* previously_highlighted_card = HighlightedCard;
    NGraphicAppearance::CTCGraphicAppearance* tc_graphic_appearance;
    if (HighlightedCard) {
        if (!HighlightedCard->Thing->GetTC(&tc_graphic_appearance))
            FABLE_RETAIL_ASSERT(false);
        tc_graphic_appearance->ClearHighlighted(this);
        HighlightedCard = 0;
    }
    if (GetGameState() != ETGS_CARDS_MAIN_GAME)
        return;
    for (std::vector<CCard*>::iterator card_it = Cards.begin(); card_it != Cards.end(); ++card_it) {
        C3DVector card_relative_pos = (*card_it)->Thing->GetPos() - GamePositionPos;
        float card_x = GamePositionRHSet.GetRight().Dot(card_relative_pos);
        float card_y = GamePositionRHSet.GetForward().Dot(card_relative_pos);
        if (pointer_x >= card_x - half_card_width) {
            if (pointer_x <= card_x + half_card_width) {
                if (pointer_y >= card_y - half_card_height) {
                    if (pointer_y <= card_y + half_card_height) {
                        HighlightedCard = *card_it;
                        break;
                    }
                }
            }
        }
    }
    if (HighlightedCard) {
        if (HighlightedCard != previously_highlighted_card)
            PlaySoundW("TAVERN_GAME_OBJECT_SELECTION_CHANGE");
        if (!HighlightedCard->Thing->GetTC(&tc_graphic_appearance))
            FABLE_RETAIL_ASSERT(false);
        tc_graphic_appearance->SetAsHighlighted(pdef->HighlightWidth, 0.0f, pdef->HighlightColourGood, false, false, NGraphicAppearance::MESH_EFFECT_PRIORITY_TARGETING, this);
    }
}
