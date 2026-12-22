// NPlayerGui::CDrawStamina::Draw(const CEnginePrimitivePrepareInfo&) -- the HUD stamina bar: the stamina graphic, the middle bar scaled by max / starting max stamina, its right cap and the fill by the stamina fraction; then (unpaused) the stamina-increase fade and its default / increase particle effects.
// Leaf: ?Draw@CDrawStamina@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064CCB3, 1,526 bytes (`ret 4` at 0x0064D2A6). Size-optimised TU with a frame pointer, like the neighbouring NPlayerGui draw rows.
// Identity: Ego_r.pdb + FableWin.pdb ?Draw@CDrawStamina@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (non-virtual). Callees: PDB or landed spellings (name_gate; the CVectorMap::LowerBound split at 0x004365B0 is old: DEBT).
// Destructors: the three CIntelligentPointer<CParticleEmitter> temporaries (`Effects[i] = ...`) die through ~CBaseIntelligentPointer 0x00A01C10, called directly
//   (0x0064D1A4, 0x0064D21C, 0x0064D29D), as this object does. The object also emits the implicit ~CIntelligentPointer<CParticleEmitter> as its own 5-byte pick-any
//   tail jump to that destructor, unreferenced. Retail keeps such jumps as separate COMDATs (42 stand-alone `jmp 0x00A01C10` after int3 padding or a ret); the derived destructor is not folded into 0x00A01C10.
#define FABLE_RETAIL_HUD_STAMINA_PASS30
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CLEAREFFECTS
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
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
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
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
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE

#pragma optimize("y", on)    // Fidelity: scaffolding, not retail: this unit's copy of C2DBoxF(const C2DBoxF&) is frameless, as its home 0x0041A7C0
#include "engine/C2DBoxF.h"
#pragma optimize("", on)
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/NPlayerGui_CDrawStamina.h"
#include "engine/NPlayerGui_Graphics.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"
#include "engine/ThingAlive.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/CWorld.h"

void NPlayerGui::CDrawStamina::Draw(const CEnginePrimitivePrepareInfo& info)
{
    const CThingPlayerCreature* phero = GetPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(phero)) {
        SetAsDrawing(true);
        const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
        const CTCHeroStats* ptc_hero_stats;
        phero->PeekTC(&ptc_hero_stats);
        if (PreviousStamina == -1) {
            PreviousStamina = ptc_hero_stats->GetStamina();
            PreviousMaxStamina = ptc_hero_stats->GetMaxStamina();
        }
        float stamina_as_percentage = (float)ptc_hero_stats->GetStamina() / ptc_hero_stats->GetMaxStamina();

        C2DVector stamina_pos = gui_def.HealthBarPos + gui_def.HealthBarStaminaOffset;
        CEnginePrimitive2DSprite stamina_sprite(
            0, GFToScreen(stamina_pos), ENGINE_2D_LAYER_4,
            gui_def.HealthBarStaminaGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 0, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[0], stamina_sprite, 0xc0);
        C2DVector stamina_effect_pos = stamina_pos + gui_def.HealthBarStaminaEffectOffset;
        long base_stamina = ptc_hero_stats->GetStartingMaxStamina();

        long extra_stamina = ptc_hero_stats->GetMaxStamina() - base_stamina;
        const CGraphicDataBank& graphic_bank = Bank;
        C2DVector stamina_bar_position = gui_def.HealthBarPos + gui_def.HealthBarStaminaBackOffset;
        float health_stamina_middle_height = (float)graphic_bank.GetGraphicFrameHeight(gui_def.HealthBarMiddleGraphic, 0);
        float health_stamina_right_width = (float)graphic_bank.GetGraphicFrameWidth(gui_def.HealthBarRightGraphic, 0);
        stamina_bar_position += gui_def.HealthBarMiddleOffset;
        float health_stamina_middle_length = gui_def.HealthBarMiddleLength - health_stamina_right_width;
        float original_max_stamina = (float)base_stamina;
        float current_max_stamina = (float)ptc_hero_stats->GetMaxStamina();
        health_stamina_middle_length *= current_max_stamina / original_max_stamina;
        C2DBoxF health_stamina_middle_box(stamina_bar_position,
            C2DExtentsF(health_stamina_middle_length, health_stamina_middle_height));
        CEnginePrimitive2DSprite health_stamina_middle_sprite(
            0, GFToScreen(health_stamina_middle_box), ENGINE_2D_LAYER_7,
            gui_def.HealthBarMiddleGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[2], health_stamina_middle_sprite, 0xc0);

        stamina_bar_position.X += health_stamina_middle_length;
        CEnginePrimitive2DSprite health_stamina_right_sprite(
            0, GFToScreen(stamina_bar_position),
            ENGINE_2D_LAYER_7, gui_def.HealthBarRightGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[3], health_stamina_right_sprite, 0xc0);

        C2DVector stamina_bar_pos = gui_def.HealthBarPos + gui_def.HealthBarStaminaInnerOffset;
        float stamina_bar_width = (gui_def.HealthBarStaminaInnerOffset.X
            - gui_def.HealthBarMiddleOffset.X + health_stamina_middle_length);
        float stamina_bar_height = (float)graphic_bank.GetGraphicFrameHeight(gui_def.HealthBarStaminaInnerGraphic, 0);
        C2DBoxF scaled_stamina_bar_box(stamina_bar_pos, C2DExtentsF(stamina_as_percentage * stamina_bar_width, stamina_bar_height));
        CEnginePrimitive2DSprite stamina_bar_sprite(
            0, GFToScreen(scaled_stamina_bar_box), ENGINE_2D_LAYER_6,
            gui_def.HealthBarStaminaInnerGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[4], stamina_bar_sprite, 0xc0);

        if (!World.IsPaused()) {
            if (PreviousMaxStamina != ptc_hero_stats->GetMaxStamina()) {
                ClearEffects(IncreaseEffects);
                IncreaseEffects.clear();
            }
            if (PreviousStamina < ptc_hero_stats->GetStamina())
                StaminaIncreaseFade.Open(1.0f, 1.0f, CRGBColour(0, 0, 0));
            else
                StaminaIncreaseFade.Close();
            StaminaIncreaseFade.Update(info.Interpolate.Current.GTPredictedTimeSinceLastRenderFrame);
            PreviousStamina = ptc_hero_stats->GetStamina();
            PreviousMaxStamina = ptc_hero_stats->GetMaxStamina();

            if (StaminaIncreaseFade.IsOpening() || StaminaIncreaseFade.IsOpen()) {
                if (Effects[0] != 0) {
                    Effects[0].Get()->Kill();
                    Effects[0] = static_cast<NParticleEngine::CParticleEmitter*>(0);
                }
                if (Effects[1] == 0) {
                    Effects[1] = NParticleEngine::GetParticleEmitterManager().Create2DEmitter(
                        gui_def.HealthBarStaminaIncreaseEffect, stamina_effect_pos, ENGINE_2D_LAYER_3, true,
                        CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f)));
                }
            } else if (StaminaIncreaseFade.IsClosed()) {
                if (Effects[1] != 0) {
                    Effects[1].Get()->Kill();
                    Effects[1] = static_cast<NParticleEngine::CParticleEmitter*>(0);
                }
            }
        }
        if (Effects[0] == 0 && Effects[1] == 0) {
            Effects[0] = NParticleEngine::GetParticleEmitterManager().Create2DEmitter(
                gui_def.HealthBarStaminaDefaultEffect, stamina_effect_pos, ENGINE_2D_LAYER_3, true,
                CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f)));
        }
    }
}