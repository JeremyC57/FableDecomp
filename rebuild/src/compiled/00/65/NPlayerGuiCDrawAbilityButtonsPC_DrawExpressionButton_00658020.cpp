// NPlayerGui::CDrawAbilityButtonsPC::DrawExpressionButton(const CEnginePrimitivePrepareInfo&, std::vector<long>&, long, long, long, float) -- draw one
//   expression button: only for a live hero thing that has the expression component (0x6f); for a valid expression index inside the column-rounded list,
//   place the button at the definition's expression origin plus the slot's button-type offset (X from the slot's type, Y from the first type) and the row
//   step, look the expression def up by its global index, and draw the button with the def's graphic at full scale (or the default graphic at a third of
//   the scale when there is no def), on layer 0x45 for type 1 and 0x44 otherwise.
// Leaf: ?DrawExpressionButton@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@AAV?$vector@JV?$allocator@J@std@@@std@@JJJM@Z
// GetPlayer is the non-const NPlayerGui::CDrawBase member ?GetPlayer@CDrawBase@NPlayerGui@@QAEAAVCPlayer@@XZ 0x00643D7C (Ego_r.pdb / FableWin.pdb;
//   returns CPlayer&).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658020, length 536 bytes (`ret 0x18`).
// Callees: GetPlayer 0x00643D7C (PlayerManager->GetMainPlayer), CPlayer::PeekPControlledCreature 0x00487DD0, GetExpressionButtonMapping 0x00657C80,
//   LowerBound 0x004365B0 (const overload), PeekGuiDef 0x00438570, button vector size 0x0043CAC0 (0x5c entries), GFA-to-screen position helper 0x00643D0C
//   (ecx = out, edx = in), CDefinitionManager::GetPDefFromGlobalIndex 0x009AD9E0, CDrawAbilityButtons::DrawButton 0x00645099, CRT free 0x00BFEA14 (vector
//   storage).
// Layout: retail CDrawAbilityButtons Columns sits at +0x28 (PDB +0x2c; the draw base is 4 bytes smaller in retail); hero thing component bits +0x20
//   (0x6f is word 3 bit 15), component map +0x44, life flags +0x91 as the landed RemoveAllHeroWeapons 0x00898600; gui def +0x214 expression origin, +0x7a4
//   row offset, +0x7ac row step, +0x7b0 default graphic, +0x7fc ability / +0x808 expression button vectors; expression def graphic +0x60.
// Shape: one nested-if body (the early exits after the vector share retail's free tail); the def pointer's destructor releases through `if (--count ==
//   0) Destroy()` and nulls; the definition manager is read into a named local ahead of the argument; the layer is a named local defaulting to 0x44.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_ANCHORS
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LIFETIMES_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_DECL
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#include "engine/EEnginePrimitiveType.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/NPlayerGui_Graphics.h"

void NPlayerGui::CDrawAbilityButtonsPC::DrawExpressionButton(const CEnginePrimitivePrepareInfo& info, std::vector<long>& expressions,
                                                             long slot, long index, long row, float scale)
{
    const CThingPlayerCreature* hero = GetPlayer().PeekPControlledCreature();
    if (hero == 0 || hero->IsDead())
        return;
    std::vector<long> types;
    GetExpressionButtonMapping(types);
    const CTCInventoryAbilities* abilities = 0;
    hero->PeekTC(&abilities);
    if (abilities) {
        if (index >= 0) {
            long count = expressions.size();
            if (index < (count + 2) / Columns * Columns && (unsigned long)index < expressions.size()) {
                const CPlayerGuiDef& def = CPlayerGui::PeekGuiDef();
                long button = def.AbilityButtons.size() + index + 7;
                C2DVector pos = GFAnchorToBottomRight(def.ABXYRingsPos);
                pos.X += def.SpecialAbilityButtons.begin()[types[slot]].Offset.X;
                pos.Y += def.SpecialAbilityButtons.begin()[types[0]].Offset.Y;
                CDefPointer<const CExpressionDef> icon;
                pos.Y += row * def.ABXYAbilityLevelOffset.Y;
                pos.Y += def.ABXYAbilityLevelInitialOffset.Y;
                if ((unsigned long)index < expressions.size())
                    icon.SetDynamicCast(World.PeekDefinitionManager().GetPDefFromGlobalIndex(expressions[index]));
                long graphic = def.ABXYAbilityUnavailableGraphic;
                float buttonScale = scale;
                if (icon.Get())
                    graphic = icon->SpriteGraphic;
                else
                    buttonScale = scale * 0.33333334f;
                EEngine2DLayer layer = ENGINE_2D_LAYER_1;
                if (types[slot] == 1)
                    layer = ENGINE_2D_LAYER_2;
                DrawButton(info, pos, buttonScale, button, graphic, false, layer);
            }
        }
    }
}
