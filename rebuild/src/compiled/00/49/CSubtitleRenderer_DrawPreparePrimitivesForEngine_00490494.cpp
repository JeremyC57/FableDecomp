// Leaf: ?DrawPreparePrimitivesForEngine@CSubtitleRenderer@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /Gr
// The font temporary expands its destructor to the native ReleaseData call at 0049060F.
#define FABLE_RETAIL_SUBTITLE_PREPARE_FONT_DTOR_PASS30
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_COPIES_PASS26

#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER_RENDERTARGET
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONGRAPHICS
#define FABLE_RETAIL_CSUBTITLERENDERER_ISFLAGSET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DEXTENTSF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_SUBTITLE_DRAW_PREPARE_PASS30
#define FABLE_RETAIL_CSUBTITLERENDERER_DRAWPREPAREPRIMITIVES
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING_SIZE_BODY_P50
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#include "engine/Direct3D9Types.h"
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/C2DVector.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DBoxF.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/CDisplayManager.h"
#include "engine/CFontBank.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/SubtitleDrawGlobals.h"
#include "engine/CFontManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
// The native 0048DB35 owner is the 17-byte size-optimized IsSubtitlingEnabled (FABLE_RETAIL_CUSERPROFILEMANAGER_SUBTITLING_SIZE_BODY_P50).
#include "engine/CUserProfileManager.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#define FABLE_RETAIL_STLP_MEM_FUN_REF_ORIGINAL_PASS22
#include "stlport/fable_algorithm.h"

#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",off)
#endif

void CSubtitleRenderer::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    const CInterpolationInfo::CInterpolationInfoSet* pinterpolation_info_set;
    if (CMainGameComponent::Get()->GetWorld().IsPaused())
        pinterpolation_info_set = &info.Interpolate.PausedCurrent;
    else
        pinterpolation_info_set = &info.Interpolate.Current;
    SkipCutsceneTimer.Update(pinterpolation_info_set->GTPredictedTimeSinceLastRenderFrame);

    if (IsDisplayingText()) {
        if (!IsFlagSet(SUBTITLE_YES_NO_CONFIRMATION) && !IsFlagSet(SUBTITLE_GAME_INFO) && !IsFlagSet(SUBTITLE_FORCE_TEXT_BOX) && IsFlagSet(SUBTITLE_CLICK_PAST)) {
            if (!CUserProfileManager::Get().IsSubtitlingEnabled()) {
                if (CMainGameComponent::Get()->PeekWorld().GetGameScriptInterface().IsInMovieSequence())
                    DisplayingText = false;
            }
        }
    }

    bool has_drawn = false;
    bool has_drawn_buttons = false;
    if (IsDisplayingText()) {
        const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
        C2DBoxF vtext_box = DrawTextPrimitives(info, VWindow, VTelevisionWindow);
        float screen_width = (float)GPDisplayManager->GetRenderTargetDimensions().X;
        C2DVector br_pos(gui_def.TextBoxTextAreaBRPos.X + screen_width - 640.0f, GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - GetBlackBarHeight());
        if (!IsInCutscene() || IsFlagSet(SUBTITLE_FORCE_TEXT_BOX)) {
            bool drawn_box = false;
            C2DBoxF text_box;
            if (!IsFlagSet(SUBTITLE_CLICK_PAST) || IsFlagSet(SUBTITLE_GAME_INFO) || IsFlagSet(SUBTITLE_FORCE_TEXT_BOX)) {
                C2DBoxF atext_box;
                GFVBoxToABox(vtext_box, atext_box);
                float text_box_width = atext_box.GetWidth() + gui_def.TextBoxBorderWidth * 2;
                float text_box_height = atext_box.GetHeight() + gui_def.TextBoxBorderHeight * 2;
                if (text_box_height < gui_def.TextBoxMinHeight)
                    text_box_height = gui_def.TextBoxMinHeight;
                {
                    const CFontBank& font = *PFontManager->GetFont(gui_def.TextBoxButtonTextFontName);
                    float total_button_width = 24.0f;
                    total_button_width += GFVXToAX(GetTextWidthFromText(Button1Text, font));
                    total_button_width += GFVXToAX(GetTextWidthFromText(Button2Text, font));
                    total_button_width += GFVXToAX(GetTextWidthFromText(Button3Text, font));
                    total_button_width += gui_def.TextBoxButtonGapWidth * 3.0f;
                    if (total_button_width > text_box_width)
                        text_box_width = total_button_width;
                }
                float box_coord_x = (GFVXToAX((float)VIRTUAL_SCREEN_WIDTH) - text_box_width) / 2.0f;
                float box_coord_y = GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - text_box_height - GetBlackBarHeight();
                if (IsFlagSet(SUBTITLE_GAME_INFO))
                    box_coord_y = (GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - text_box_height) / 2.0f;
                text_box = C2DBoxF(C2DVector(box_coord_x, box_coord_y), C2DExtentsF(text_box_width, text_box_height));
                DrawTextBox(info, PrimitiveHandles, text_box);
                drawn_box = true;
                br_pos.X = text_box.BRX - gui_def.TextBoxButtonGapWidth;
                if (IsFlagSet(SUBTITLE_GAME_INFO))
                    br_pos.Y = text_box.BRY;
            }
            has_drawn_buttons = DrawButtonText(br_pos, drawn_box);
            if (has_drawn_buttons)
                DrawButtonGraphics(info, ButtonPrimitiveHandles, br_pos, drawn_box);
            has_drawn = true;
        }
    }
    if (!has_drawn) {
        if (IsInCutscene() || Button2TextOverridden) {
            const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
            float screen_width = (float)GPDisplayManager->GetRenderTargetDimensions().X;
            C2DVector br_pos(gui_def.TextBoxTextAreaBRPos.X + screen_width - 640.0f - 10.0f, GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - GetBlackBarHeight());
            has_drawn_buttons = DrawButtonText(br_pos, false);
            if (has_drawn_buttons)
                DrawButtonGraphics(info, ButtonPrimitiveHandles, br_pos, false);
            has_drawn = true;
        } else if (!CUserProfileManager::Get().IsSubtitlingEnabled() && IsFlagSet(SUBTITLE_CLICK_PAST)) {
            const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
            float screen_width = (float)GPDisplayManager->GetRenderTargetDimensions().X;
            C2DVector br_pos(gui_def.TextBoxTextAreaBRPos.X + screen_width - 640.0f, GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - GetBlackBarHeight());
            has_drawn_buttons = DrawButtonText(br_pos, false);
            TextTimer = 0.25f;
            if (has_drawn_buttons)
                DrawButtonGraphics(info, ButtonPrimitiveHandles, br_pos, false);
            has_drawn = true;
        }
    }
    if (!has_drawn) {
        std::for_each(PrimitiveHandles.begin(), PrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
        std::for_each(EmbeddedPrimitiveHandles.begin(), EmbeddedPrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
    }
    if (!has_drawn_buttons)
        std::for_each(ButtonPrimitiveHandles.begin(), ButtonPrimitiveHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
}

#ifdef _MSC_VER
// End the size-optimized subtitle method. Pending shared templates use /O2.
#pragma optimize("",on)
#endif