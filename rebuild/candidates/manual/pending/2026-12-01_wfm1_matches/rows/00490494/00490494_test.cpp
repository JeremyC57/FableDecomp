#define FABLE_RETAIL_STLP_FOR_EACH_BODY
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
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",off)
#endif
// The native 0048DB35 owner is the 17-byte size-optimized IsSubtitlingEnabled.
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> struct Record {
    union { double align; unsigned char bytes[sizeof(T)]; } store;
    T& value() { return *reinterpret_cast<T*>(store.bytes); }
};
static Record<CSubtitleRenderer> renderer;
static Record<CPlayerGuiDef> gui;
static Record<CUserProfileManager> profile;
static Record<CMainGameComponent> main_game;
static Record<CWorld> world;
static Record<CFontBank> font_record;
static Record<CFontManager> font_manager;
static Record<CDisplayManager> display_manager;
static Record<CEnginePrimitivePrepareInfo> prepare;
static void* script_slots[396];
static void** script_pointer = script_slots;
static bool in_movie, buttons;
static unsigned int cases, failures, text_draws, box_draws, button_draws, graphics_draws, font_widths, movie_checks;
static unsigned int clears[3], releases;
static CCPPointerInfo* retained_info;
static void __fastcall font_release(void* p) { ++releases;if (p!=&font_record.value()) ++failures; }
static Record<CEnginePrimitiveHandle> handles[3][4];
static float x_seen,y_seen,box_x,box_y,box_width,box_height;
static bool box_seen, tall;
static void check(bool ok) { if (!ok) { if (failures < 8) printf("failed case %u\n", cases); ++failures; } }
static void store_pointer(void* dest, void* value) { memcpy(dest,&value,sizeof(value)); }
CMainGameComponent* CMainGameComponent::PMainGameComponent = &main_game.value();
CDisplayManager* GPDisplayManager = &display_manager.value();
CFontManager* PFontManager = &font_manager.value();
double VIRTUAL_SCREEN_HEIGHT = 480.0, VIRTUAL_SCREEN_WIDTH = 640.0;
CUserProfileManager& __fastcall CUserProfileManager::Get() { return profile.value(); }
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { return gui.value(); }
const C2DExtentsI CDisplayManager::GetRenderTargetDimensions() { check(this == GPDisplayManager); return C2DExtentsI(800,600); }
float __fastcall GFVXToAX(float x) { return x * 1.25f; }
float __fastcall GFVYToAY(float y) { return y * 1.25f; }
void __fastcall GFVBoxToABox(const C2DBoxF& in, C2DBoxF& out) {
    check(in.TLX==4 && in.TLY==7 && in.BRX==44 && in.BRY==47);
    out.TLX=10; out.TLY=15; out.BRX=tall?210.0f:50.0f; out.BRY=tall?215.0f:30.0f;
}
C2DBoxF CSubtitleRenderer::DrawTextPrimitives(const CEnginePrimitivePrepareInfo& info,const C2DBoxF& window,const C2DBoxF& tv) {
    ++text_draws;check(&info==&prepare.value() && &window==&VWindow && &tv==&VTelevisionWindow);
    C2DBoxF v;v.TLX=4;v.TLY=7;v.BRX=44;v.BRY=47;return v;
}
float CSubtitleRenderer::GetBlackBarHeight() const { return 40; }
CCountedPointer<CFontBank> CFontManager::GetFont(const CCharString& name) {
    check(this==PFontManager && &name==&gui.value().TextBoxButtonTextFontName);
    CCountedPointer<CFontBank> p;p.Data=&font_record.value();
    if (cases%3) {
        p.Info=new CCPPointerInfo(cases%3, font_release, p.Data);
        if (cases%3==2) retained_info=p.Info;
    }
    return p;
}
float CSubtitleRenderer::GetTextWidthFromText(const CWideString& t,const CFontBank& f) const {
    check(&f==&font_record.value());++font_widths;
    if (&t==&Button1Text) return 8;
    if (&t==&Button2Text) return 16;
    check(&t==&Button3Text);return 24;
}
void CSubtitleRenderer::DrawTextBox(const CEnginePrimitivePrepareInfo& info,std::vector<CEnginePrimitiveHandle>& v,const C2DBoxF& box) {
    check(&info==&prepare.value() && &v==&PrimitiveHandles);++box_draws;
    box_x=box.TLX;box_y=box.TLY;box_width=box.BRX-box.TLX;box_height=box.BRY-box.TLY;
}
bool CSubtitleRenderer::DrawButtonText(const C2DVector& pos,bool boxed) {
    x_seen=pos.X;y_seen=pos.Y;box_seen=boxed;++button_draws;return buttons;
}
bool CSubtitleRenderer::DrawButtonGraphics(const CEnginePrimitivePrepareInfo& info,std::vector<CEnginePrimitiveHandle>& v,const C2DVector& p,bool boxed) {
    check(&info==&prepare.value() && &v==&ButtonPrimitiveHandles && p.X==x_seen && p.Y==y_seen && boxed==box_seen);
    ++graphics_draws;return (cases&1)!=0;
}
static bool __fastcall movie_callback(void* self,void*) { check(self==&script_pointer);++movie_checks;return in_movie; }
void CEnginePrimitiveHandle::Clear() {
    for (unsigned int j=0;j<3;++j) {
        if (clears[j]<4 && this==&handles[j][clears[j]].value()) { ++clears[j];return; }
    }
    check(false);
}
static void range(void* v,unsigned int category,unsigned int n) {
    char* p=static_cast<char*>(v);store_pointer(p,&handles[category][0]);
    store_pointer(p+4,handles[category]+n);store_pointer(p+8,handles[category]+4);
}
int main() {
    CSubtitleRenderer& r=renderer.value();
    CPlayerGuiDef& g=gui.value();
    g.TextBoxTextAreaBRPos.X=321;g.TextBoxMinHeight=90;g.TextBoxBorderWidth=3;g.TextBoxBorderHeight=7;g.TextBoxButtonGapWidth=8;
    store_pointer(main_game.store.bytes+0x24,&world.value());store_pointer(world.store.bytes+0x38,&script_pointer);
    script_slots[395]=(void*)&movie_callback;
    float elapsed=2,paused_elapsed=5;
    memcpy(prepare.store.bytes,&elapsed,4);memcpy(prepare.store.bytes+0x10,&paused_elapsed,4);
    for (unsigned int bits=0;bits<8192;++bits) {
        ++cases;
        const bool initial=(bits&1)!=0, cut=(bits&2)!=0, override_button=(bits&4)!=0, enabled=(bits&8)!=0;
        const bool click=(bits&16)!=0, confirm=(bits&32)!=0, game=(bits&64)!=0, force=(bits&128)!=0;
        in_movie=(bits&256)!=0;buttons=(bits&512)!=0;tall=(bits&1024)!=0;
        const bool paused=(bits&2048)!=0, use_new=(bits&4096)!=0;
        r.DisplayingText=initial;r.InCutscene=cut;r.Button2TextOverridden=override_button;
        r.DisplayFlags=(click?2:0)|(confirm?4:0)|(game?8:0)|(force?32:0);
        r.TextTimer=17;r.SkipCutsceneTimer.FadeInTime=20;r.SkipCutsceneTimer.Opening=true;r.SkipCutsceneTimer.OpenTimer=1;
        world.store.bytes[0xa4]=paused;profile.store.bytes[0xc]=use_new;profile.store.bytes[0xd]=use_new?!enabled:enabled;profile.store.bytes[0xcd]=use_new?enabled:!enabled;
        const unsigned int n=bits%5;
        range(&r.PrimitiveHandles,0,n);range(&r.EmbeddedPrimitiveHandles,1,4-n);range(&r.ButtonPrimitiveHandles,2,(n+2)%5);
        text_draws=box_draws=button_draws=graphics_draws=font_widths=movie_checks=releases=0;retained_info=0;
        clears[0]=clears[1]=clears[2]=0;
        r.DrawPreparePrimitivesForEngine(prepare.value());
        const bool test_movie=initial && click && !confirm && !game && !force && !enabled;
        const bool shown=initial && !(test_movie && in_movie);
        const bool main_buttons=shown && (!cut || force), secondary=!main_buttons && (cut || override_button);
        const bool timed=!main_buttons && !secondary && !enabled && click;
        const bool any_button=main_buttons || secondary || timed, box=main_buttons && (!click || game || force);
        check(r.DisplayingText==shown && movie_checks==unsigned(test_movie) && text_draws==unsigned(shown));
        check(r.SkipCutsceneTimer.OpenTimer==(paused?6:3) && r.TextTimer==(timed?.25f:17.f));
        check(releases==unsigned(box && cases%3==1));
        if (retained_info) { check(box && cases%3==2 && retained_info->RefCount==1);delete retained_info; }
        check(box_draws==unsigned(box) && font_widths==(box?3u:0u));
        check(button_draws==unsigned(any_button) && graphics_draws==unsigned(any_button && buttons));
        check(clears[0]==(any_button?0u:n) && clears[1]==(any_button?0u:4-n));
        check(clears[2]==(any_button && buttons?0u:(n+2)%5));
        const float width=tall?206.0f:108.0f, height=tall?214.0f:90.0f;
        const float left=(800-width)/2,top=game?(600-height)/2:560-height;
        if (box) check(box_x==left && box_y==top && box_width==width && box_height==height);
        if (any_button) check(box_seen==box && x_seen==(box?left+width-8:(secondary?471.f:481.f)) && y_seen==(box && game?top+height:560.f));
    }
    if (failures) return 1;
    puts("00490494_TEST PASS");return 0;
}
