#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_CLOCK_CORNERS_OWNER_PASS30
#define FABLE_RETAIL_C2DBOXF_EXTENT_NAMED
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
// 0064822A NPlayerGui::CDrawCombatMultiplier::Draw
// Leaf: ?Draw@CDrawCombatMultiplier@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /O1 /Oy-
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_C2DBOXF_EXTENTS_OWNER_SPEED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_EXTENTS_BODY_PASS26
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_CREATE2D
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE

#define FABLE_RETAIL_HUD_COMBAT_MULTIPLIER_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MEM_FUN_REF_ORIGINAL_PASS22

#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FRACTIONCOMPLETE
#define FABLE_RETAIL_CPLAYERGUI_DRAWTEXT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_STRING_HELPERS
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitive2DClockSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/NPlayerGui_CDrawCombatMultiplier.h"
#include "engine/NPlayerGui_Graphics.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroExperience.h"
#include "engine/ThingAlive.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CFontBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFIntToWideString.h"
#include "engine/SubtitleDrawGlobals.h"
#include "stlport/fable_algorithm.h"
#include "engine/NPlayerGuiCombatIndex.inl"
#include "engine/NPlayerGuiCombatDraw.inl"


void NPlayerGui::CDrawCombatMultiplier::Draw(const CEnginePrimitivePrepareInfo& info)
{
    std::for_each(PrimitiveHandles.begin(), PrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
    const CThingPlayerCreature* pcreature = GetPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(pcreature)) {
        const CTCHeroExperience* ptc_hero_exp;
        if (pcreature->PeekTC(&ptc_hero_exp)) {
            long multiplier = ptc_hero_exp->GetExperiencePickUpMultiplier();
            float running_percentage = ptc_hero_exp->GetExperiencePickupMultiplierCurrentLevelFractionComplete();
            if (running_percentage > DELTA_NOTIONAL_ZERO || multiplier > 1) {
                SetAsDrawing(true);
                const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
                long locks = ptc_hero_exp->GetExperienceMultiplierFallbackIndex();
                long handle_index = 0;
                C2DVector lock_pos = gui_def.CombatPos;
                long lock_layer = ENGINE_2D_LAYER_7;
                long max_graphic_index = gui_def.CombatLockedGraphics.size() - 1;
                if (0) {} else for (long i = 0; i < locks; ++i, ++handle_index) {
                    long graphic = gui_def.CombatLockedGraphics[max_graphic_index];
                    if (i < max_graphic_index)
                        graphic = gui_def.CombatLockedGraphics[i];
                    CEnginePrimitive2DSprite lock_sprite(0, GFToScreen(lock_pos), (EEngine2DLayer)lock_layer,
                        graphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                        0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 0, C2DVector(0, 0), C2DVector(0, 0));
                    info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], lock_sprite, 0xc0);
                    lock_pos += gui_def.CombatLockedOffset;
                    --lock_layer;
                    if (lock_layer <= ENGINE_2D_LAYER_4)
                        lock_layer = ENGINE_2D_LAYER_7;
                }
                C2DVector ring_pos = lock_pos + gui_def.CombatRingOffset;
                C2DVector current_pos = lock_pos + gui_def.CombatCurrentOffset;
                long current_lock_index = locks;
                if (current_lock_index > max_graphic_index)
                    max_graphic_index = current_lock_index;
                long graphic = gui_def.CombatLockedGraphics[current_lock_index];
                CEnginePrimitive2DSprite current_sprite(0, GFToScreen(current_pos), ENGINE_2D_LAYER_2,
                    graphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                    0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 0, C2DVector(0, 0), C2DVector(0, 0));
                info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], current_sprite, 0xc0);
                const CFontBank& font = Component.PeekMainFont();
                C2DVector v_multiplier_text_pos;
                C2DVector multiplier_text_pos = lock_pos + gui_def.CombatCurrentTextOffset;
                GFACoordToVCoord(multiplier_text_pos, v_multiplier_text_pos);
                PlayerGui.Draw2DText(v_multiplier_text_pos, GFIntToWideString(multiplier), font,
                    CRGBColour(255, 255, 255, ScaleAlpha(255)), 0.85f, ENGINE_2D_LAYER_2, false);
                ++handle_index;
                C2DVector running_hits_pos = lock_pos + gui_def.CombatCountOffsets[0];
                CEnginePrimitive2DClockSprite current_hit_sprite(0, GFToScreen(running_hits_pos),
                    ENGINE_2D_LAYER_3, gui_def.CombatRingBlackGraphic, 0, CRGBColour(0, 0, 0, ScaleAlpha(255)),
                    gui_def.CombatRingWhiteGraphic, 0, CRGBColour(255, 255, 255, ScaleAlpha(255)),
                    ENGINE_PRIMITIVE_BLEND_ALPHA, running_percentage, running_percentage,
                    C2DVector(0, 0), C2DVector(0, 0), 2, ENGINE_INTERPOLATION_SET_0);
                info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], current_hit_sprite, 0xc0);
                ++handle_index;
                C2DVector cross_pos = lock_pos + gui_def.CombatCrossOffset;
                CEnginePrimitive2DSprite cross_sprite(0, GFToScreen(cross_pos), ENGINE_2D_LAYER_1,
                    gui_def.CombatCrossGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                    0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 0, C2DVector(0, 0), C2DVector(0, 0));
                info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], cross_sprite, 0xc0);
                const CGraphicDataBank& graphic_bank = Bank;
                float box_height = (float)graphic_bank.GetGraphicFrameHeight(gui_def.CombatMiddleGraphic, 0);
                float box_width = font.GetStringWidth(GFIntToWideString(multiplier)) + gui_def.CombatMiddleMinWidth;
                C2DVector bar_pos = lock_pos + gui_def.CombatMiddleOffset;
                C2DBoxF bar_box(bar_pos, C2DExtentsF(box_width, box_height));
                ++handle_index;
                CEnginePrimitive2DSprite bar_sprite(0, GFToScreen(bar_box), ENGINE_2D_LAYER_4,
                    gui_def.CombatMiddleGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                    0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0, 0), C2DVector(0, 0));
                info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], bar_sprite, 0xc0);
                ++handle_index;
                bar_pos.X += bar_box.GetWidth();
                CEnginePrimitive2DSprite bar_end_sprite(0, GFToScreen(bar_pos), ENGINE_2D_LAYER_4,
                    gui_def.CombatEndGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                    0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0, 0), C2DVector(0, 0));
                info.Engine.SetPersistentPrimitive(PrimitiveHandles[handle_index], bar_end_sprite, 0xc0);
            }
        }
    }
}
