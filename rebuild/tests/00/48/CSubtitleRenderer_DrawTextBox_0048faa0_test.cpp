#define FABLE_RETAIL_SUBTITLE_DRAW_TEXT_BOX_PASS30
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
#include "engine/NUISystem_CManager.h"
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

#ifdef _MSC_VER
#pragma optimize("",off)
#endif
#include <stdio.h>
#include <string.h>
template<class T> struct Record {
    union { double alignment; unsigned char bytes[sizeof(T)]; } storage;
    T& get() { return *reinterpret_cast<T*>(storage.bytes); }
};
static const CEnginePrimitivePrepareInfo* expected_info;
static const C2DBoxF* expected_box;
static const std::vector<CEnginePrimitiveHandle>* expected_handles;
static unsigned int calls, failures;
void __fastcall CSubtitleRenderer::DrawBox(const CEnginePrimitivePrepareInfo& info,
    std::vector<CEnginePrimitiveHandle>& handles, const C2DBoxF& box, EEngine2DLayer layer)
{
    ++calls;
    if (&info != expected_info || &handles != expected_handles ||
        &box != expected_box || layer != ENGINE_2D_LAYER_4) ++failures;
}
// The class entry point provides access to the private member in the production object.
void CSubtitleRenderer::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    if (DisplayingText) DrawTextBox(info, PrimitiveHandles, VWindow);
    else DrawTextBox(info, ButtonPrimitiveHandles, VTelevisionWindow);
}
int main()
{
    Record<CSubtitleRenderer> renderers[3];
    Record<CEnginePrimitivePrepareInfo> infos[4];
    for (unsigned i=0; i<3; ++i) for (unsigned j=0; j<4; ++j) for (unsigned text=0; text<2; ++text) {
        CSubtitleRenderer& renderer=renderers[i].get();
        renderer.DisplayingText=text!=0;
        expected_info=&infos[j].get();
        expected_box=text ? &renderer.VWindow : &renderer.VTelevisionWindow;
        expected_handles=text ? &renderer.PrimitiveHandles : &renderer.ButtonPrimitiveHandles;
        renderer.DrawPreparePrimitivesForEngine(*expected_info);
    }
    if (failures || calls!=24) return 1;
    puts("0048faa0_TEST PASS (24 argument identity cases)");
    return 0;
}
