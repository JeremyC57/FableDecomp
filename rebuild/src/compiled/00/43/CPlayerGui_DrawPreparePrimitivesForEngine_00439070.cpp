// CPlayerGui::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info) -- per-frame HUD build: gamma / HUD alpha from the profile, the gui lighting to the engine, the gui timers, every NPlayerGui illustrator, the debug TGA sprite
// Inline-budget: /d2inlT63 (per-row flag, source untouched) -- the CEnginePrimitive2DSprite texture/position ctor (0x0043FA20) has its inline body visible (retail COMDAT in this TU) but retail CALLS it at 0x00439A29; VC7.1's heuristic inliner expands it at the default threshold 74 and at 64, calls it at 63, and at 62 also stops expanding other callees (2422 bytes). Smallest (only) N that matches: 63.
// Leaf: ?DrawPreparePrimitivesForEngine@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /d2inlT63
// Retail: Fable.exe (TLC, VC7.1) @ 0x00439070, 2613 bytes, `ret 4`.
// Spellings: FITTED -- the six drawHud disjuncts as an "if (a) drawHud = false; else if (b) ..." chain (same bytes as one ||; chosen by the
// packer weight it gives drawHud: 3 -> 8, which creates its slot first; the || spellings grade 16 / 20 hunks, NOTES.md). EVIDENCED -- CTexture::GetHeight /
// GetWidth inline accessors in pos's initializer (FableWin COMDATs 0x01A7EC70 / 0x01A7ECA0 beside this row in the CPlayerGui TU; fwsize SAME); the sprite
// ctor body visible (FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_TEXTURE_POS_CTOR_BODY: FableWin COMDAT 0x01A7E8F0 in this TU; the text grades MATCH against
// 0x0043FA20 on its own): c2 then sees that pos is not captured, which frees pos's frame slot for the GetHeight C2DExtentsI temp (0x00439943);
// the frame counter static named from the anniversary PDB (one weak source).
// NF550 (2026-11-30; F548-8, RHP5-9): the screen-fade test is spelled IsScreenFadeOut() && GetScreenFadeOutAlpha() == 255 in place, not
//   through CDisplayEngine::IsScreenFullyFadedOut. Retail inlines that alpha form here (0x00439395..0x004393B2: Active +0xBC, then
//   GetFadeInOutAlpha 0x004348D0 * 255 compared with 0xFF), while the out-of-line IsScreenFullyFadedOut 0x004A9210 tests Active / Opening /
//   Closing: one inline name cannot carry both bodies, so this TU did not call it. FableWin.pdb agrees: GetScreenFadeOutAlpha's COMDAT
//   (0x01A7EB70) sits in this TU's run beside GetWidth / GetHeight (0x01A7EC70 / 0x01A7ECA0), while IsScreenFullyFadedOut's is far off
//   (0x01B389F0). The object no longer emits the 45-byte alpha-form IsScreenFullyFadedOut copy that read
//   NEQ at 0x004A9210.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_MEM_FUN_PTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CHILD
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER_ISMULTIPLAYERGAMEACTIVE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_SETGAMMARAMP
#define FABLE_RETAIL_CDISPLAYENGINE_ISLETTERBOXMODE
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_ISSCREENFULLYFADEDOUT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUI_CRIME
#define FABLE_RETAIL_CPLAYERGUI_DRAWPREPAREPRIMITIVES
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_DRAWPREPAREPRIMITIVES
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONGRAPHICS
#define FABLE_RETAIL_CSUBTITLERENDERER_ISFLAGSET
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_TEXTURE_POS_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_TEXTURE_POS_CTOR_BODY
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CRGBFLOATCOLOUR_INITIALISE_CTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_WATERDYNAMIC
#define FABLE_RETAIL_CTEXTURE_GETWIDTH
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GAMMA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CTCQUICKACCESSMENU_DEACTIVATE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_DRAW
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_CLEAR
#define FABLE_RETAIL_CDRAWQUESTINFO_MINIGAMETYPE
#define FABLE_RETAIL_CDRAWQUESTINFO_DRAW
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_algorithm.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/EPlayerMode.h"
#include "engine/CUserProfileManager.h"
#include "engine/CInterpolationInfo.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTexture.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/NPlayerGui_CStatBar.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/NPlayerGui_CDrawDamage.h"
#include "engine/NPlayerGui_CDrawNPCName.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/NPlayerGui_CDrawHighlightingTargetingCursor.h"
#include "engine/NPlayerGui_CDrawSpiritTargetingCursor.h"
#include "engine/CDrawMiniMap.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES               // HP18 (RHP16-2): the class from its shared header (was a one-line local model)
#include "engine/NPlayerGui_CDrawStatUpdates.h"

// Ego_r.pdb / FableWin.pdb ?GFVXToAX@@YIMM@Z / ?GFVYToAY@@YIMM@Z (retail 0x009E1E10 / 0x009E1E40, landed) and the virtual screen
// size doubles (0x013961E8 / 0x013961F0, rebuild/oracles/reloc_bindings.tsv VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT).
float __fastcall GFVXToAX(float x);
float __fastcall GFVYToAY(float y);
extern double VIRTUAL_SCREEN_WIDTH;
extern double VIRTUAL_SCREEN_HEIGHT;

// NPlayerGui illustrators with no shared header (CDrawMiniMap comes from engine/CDrawMiniMap.h, opt-in ..._CDRAWMINIMAP_CLASS): Ego_r.pdb names (RTTI .?AV<Class>@NPlayerGui@@ : CDrawBase); only the members the
// row calls (Draw out of line at the retail addresses noted, ClearEffects, the two virtual Draws at slot 2).
namespace NPlayerGui {
class CDrawHealth : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };   // 0x00647AB4 / 0x00644644
class CDrawStamina : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };  // 0x0064CCB3 / 0x0064464C
class CDrawCombatMultiplier : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };            // 0x0064822A
class CDrawSpiritsHealth : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };               // 0x0064E2CC
class CDrawScreenFade : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                  // 0x006495A8
class CDrawMoney : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                       // 0x006441F6
class CDrawRenown : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                      // 0x0064483D
class CDrawMorality : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                    // 0x006448A4
class CDrawExperience : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                  // 0x00646F67
class CDrawCrime : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                       // 0x006442AE
class CDrawReceivedItems : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };               // 0x0064E978
class CDrawFishingGame : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                 // 0x00649E8B
class CDrawAutoPickups : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                 // 0x006443AC
class CDrawPerceivers : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                  // 0x0064499C
class CDrawGuildSeal : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                   // 0x0064A639
class CDrawQuickAccessIcons : public CDrawBase { public: virtual void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };   // slot 2 / 0x00645605
class CDrawScriptScreenText : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };            // 0x0064560D
class CDrawTargetInfo : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                  // 0x0064B8B3
class CDrawWorldTime : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                   // 0x0064CA15
class CDrawAbilityButtons : public CDrawBase { public: virtual void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };     // slot 2 / 0x0064528A
class CDrawLetterBoxBlackBars : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };          // 0x00644677
class CDrawProjectileTargetingCentre : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };   // 0x00647575
class CDrawMeleeActionButtonEffects : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };   // 0x00646580 / 0x00645821
class CDrawSpiritScores : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                // 0x00644424
class CDraw2DText : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                      // 0x006541D1
class CDrawMouseCursor : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };                 // 0x006571D0
}
using namespace NPlayerGui;

// Ego_r.pdb / FableWin.pdb ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ, out of line at 0x00438570 (same TU; expanded four times here).
// Text of the landed CPlayerGui ctor 0x0043B570.
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *reinterpret_cast<const CPlayerGuiDef*>(PGuiDef.InternalGetObject());   // header debt: CPlayerGuiDef.h flattens its CDefClassBase base
}

// Anniversary PDB (WellingtonGame-Xbox360-Test.pdb) file-static S_LDATA32 (long); retail 0x013B8784.
static long GNumberOfTimesDrawPreparePrimitivesForEngineHasBeenCalledBeforeUseProfileGammaShouldBeApplied;

void CPlayerGui::DrawPreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    const CInterpolationInfo::CInterpolationInfoSet& set = World->IsPaused() ? info.Interpolate.PausedCurrent : info.Interpolate.Current;
    if (GNumberOfTimesDrawPreparePrimitivesForEngineHasBeenCalledBeforeUseProfileGammaShouldBeApplied <= 2 && ++GNumberOfTimesDrawPreparePrimitivesForEngineHasBeenCalledBeforeUseProfileGammaShouldBeApplied == 2)
        CMainGameComponent::Get()->GetDisplayEngine().SetGammaRamp(CUserProfileManager::Get().GetGamma());
    Alpha = CUserProfileManager::Get().GetHUDAlpha();
    {
        CRGBFloatColour backlight(PeekGuiDef().BacklightColour);
        CRGBFloatColour diffuse(PeekGuiDef().DiffuseColour);
        CRGBFloatColour ambient(PeekGuiDef().AmbientColour);
        info.Engine.Set2DPrimitiveLightingParameters(PeekGuiDef().DiffuseVector, ambient, diffuse, backlight);
    }
    RenderUpdateGuiTimers(set);
    std::vector<CDrawBase*>::iterator end = Illustrators.end();
    for (std::vector<CDrawBase*>::iterator it = Illustrators.begin(); it != end; ++it)
        (*it)->SetAsDrawing(false);
    PDrawMiniMap->Update(info);
    if (GuiMode != 1 || ForceAllowSubtitleToRender)
        SubtitleRenderer.DrawPreparePrimitivesForEngine(info);
    if (GuiMode != 1) {
        PDrawScreenFade->Draw(info);
        if (Component->PeekDisplayEngine().IsLetterBoxMode())
            PDrawLetterBoxBlackBars->Draw(info);
        bool drawHud = true;
        if (PDrawScreenFade->IsDrawing() && Component->PeekDisplayEngine().IsScreenFadeOut() && Component->PeekDisplayEngine().GetScreenFadeOutAlpha() == 255)
            drawHud = false;
        else if (SubtitleRenderer.IsInCutscene())
            drawHud = false;
        else if (World->GetGameScriptInterface().IsInMovieSequence())
            drawHud = false;
        else if (SubtitleRenderer.IsDisplayingText() && SubtitleRenderer.IsFlagSet((ESubtitleFlag)0x28))
            drawHud = false;
        else if (Component->PeekDisplayEngine().IsLetterBoxMode() && SubtitleRenderer.IsDisplayingText())
            drawHud = false;
        else if (PlayerManager->GetMainPlayer().GetCurrentMode() == PLAYER_MODE_FIRST_PERSON)
            drawHud = false;
        CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE(hero)) {
            if (PlayerManager->GetMainPlayer().GetCurrentMode() != PLAYER_MODE_FIRST_PERSON) {
                PDrawFishingGame->Draw(info);
                PDrawReceivedItems->Draw(info);
                if (PDrawQuestInfo->GetMiniGameType() == MINIGAME_ORACLE) {
                    PDrawQuickAccessIcons->Draw(info);
                    PDrawQuestInfo->Draw(info, true);
                }
                CTCQuickAccessMenu* menu;
                if (PlayerManager->GetMainPlayer().GetPControlledCreature()->GetTC(TCI_QUICK_ACCESS_MENU, &menu)) {
                    if (!SubtitleRenderer.IsDisplayingText() && !World->GetGameScriptInterface().IsInMovieSequence() && !PDrawFishingGame->IsDrawing() && drawHud)
                        menu->DrawPreparePrimitivesForRendering(info);
                    else
                        menu->Deactivate();
                }
                if (!SubtitleRenderer.IsDisplayingText()) {
                    if (!SubtitleRenderer.IsInCutscene() && !World->GetGameScriptInterface().IsInMovieSequence() && !PDrawFishingGame->IsDrawing()
                        && (PDrawQuestInfo->GetMiniGameType() == MINIGAME_NONE || PDrawQuestInfo->GetMiniGameType() == MINIGAME_TROPHY))
                        PDrawMiniMap->Draw(info, drawHud);
                    if (!Component->PeekDisplayEngine().IsScreenFadeOut()) {
                        if (PDrawQuestInfo->GetMiniGameType() != MINIGAME_NONE) {
                            if (PDrawQuestInfo->GetMiniGameType() == MINIGAME_ORACLE)
                                PDrawQuestInfo->Draw(info, true);
                            else
                                PDrawQuestInfo->DrawMiniGameInfo(info);
                        }
                        else if (!SubtitleRenderer.IsInCutscene() && !World->GetGameScriptInterface().IsInMovieSequence() && !PDrawFishingGame->IsDrawing())
                            PDrawQuestInfo->Draw(info, false);
                    }
                }
            }
            if (drawHud) {
                if (LiveGuiMode)
                    PDrawMouseCursor->Draw(info);
                if (DisplayBottomHalfGUI) {
                    PDrawNPCName->Draw(info);
                    if (DisplayBottomHalfGUI && PCrime->CurrentValue > 0.0f && !SubtitleRenderer.IsDisplayingText())
                        SetCrimeAsDisplaying();
                }
                PDrawHealth->Draw(info);
                if (!hero->IsChild())
                    PDrawStamina->Draw(info);
                if (DisplayBottomHalfGUI) {
                    PDrawExperience->Draw(info);
                    PDrawStatUpdates->Draw(info);
                    PDrawAutoPickups->Draw(info);
                    PDrawCombatMultiplier->Draw(info);
                    PDrawProjectileTargetingCentre->Draw(info);
                }
                if (PDrawMiniMap->IsDrawing()) {
                    if (ShowTime)
                        PDrawWorldTime->Draw(info);
                    PDrawPerceivers->Draw(info);
                }
                if (!SubtitleRenderer.IsDisplayingText() && DisplayBottomHalfGUI) {
                    if (!PDrawProjectileTargetingCentre->IsDrawing())
                        PDrawMoney->Draw(info);
                    PDrawRenown->Draw(info);
                    PDrawMorality->Draw(info);
                    PDrawCrime->Draw(info);
                    PDrawScriptScreenText->Draw(info);
                    PDrawAbilityButtons->Draw(info);
                    PDrawMeleeActionButtonEffects->Draw(info);
                    PDrawDamage->Draw(info);
                    if (!PDrawProjectileTargetingCentre->IsDrawing()) {
                        PDrawGuildSeal->Draw(info);
                        PDrawQuickAccessIcons->Draw(info);
                    }
                    PDrawTargetInfo->Draw(info);
                    PDrawHighlightingTargetingCursor->Draw(info);
                    if (PlayerManager->IsMultiplayerGameActive()) {
                        PDrawSpiritScores->Draw(info);
                        PDrawSpiritsHealth->Draw(info);
                        PDrawSpiritTargetingCursor->Draw(info);
                    }
                }
                if (ShowMoneyBag)
                    SetMoneyAsDisplaying();
                else {
                    CThing* target = PDrawHighlightingTargetingCursor->GetPTargetedThing();
                    if (IS_THING_ALIVE(target) && target->HasTC(TCI_SHOP_KEEPER))
                        SetMoneyAsDisplaying();
                    else if (hero->HasTC(TCI_VOLUME_CONTAINMENT_TRACKER)) {
                        const CTCVolumeContainmentTracker* tracker;
                        hero->PeekTC(TCI_VOLUME_CONTAINMENT_TRACKER, &tracker);
                        CThing* inside = tracker->GetPThingInside();
                        if (inside && inside->HasTC(TCI_SHOP))
                            SetMoneyAsDisplaying();
                    }
                }
            }
            else if (PDrawQuestInfo->GetMiniGameType() == MINIGAME_PICKPOCKET || PDrawQuestInfo->GetMiniGameType() == MINIGAME_PICKLOCK
                     || PDrawQuestInfo->GetMiniGameType() == MINIGAME_STEAL)
                PDrawHighlightingTargetingCursor->Draw(info);
            else
                PDrawHighlightingTargetingCursor->Clear();
        }
    }
    PDraw2DText->Draw(info);
    if (!PDrawHealth->IsDrawing()) PDrawHealth->ClearEffects();
    if (!PDrawStamina->IsDrawing()) PDrawStamina->ClearEffects();
    if (!PDrawAbilityButtons->IsDrawing()) PDrawAbilityButtons->ClearEffects();
    if (!PDrawQuickAccessIcons->IsDrawing()) PDrawQuickAccessIcons->ClearEffects();
    if (!PDrawMeleeActionButtonEffects->IsDrawing()) PDrawMeleeActionButtonEffects->ClearEffects();
    if (DrawingDebugTGA) {
        C2DVector pos((GFVXToAX((float)VIRTUAL_SCREEN_WIDTH) - (float)DebugTGATexture.GetWidth(0)) * 0.5f, (GFVYToAY((float)VIRTUAL_SCREEN_HEIGHT) - (float)DebugTGATexture.GetHeight(0)) * 0.5f);
        CEnginePrimitive2DSprite sprite(0, pos, ENGINE_2D_LAYER_0, DebugTGATexture, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
                                        0.0f, 0.0f, 0xff, 0xff, 0xff, 0xff, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(DebugTGAPrimitiveHandle, sprite, 0x40);
    }
    else
        DebugTGAPrimitiveHandle.Clear();
    std::for_each(Illustrators.begin(), Illustrators.end(), std::mem_fun(&CDrawBase::ClearPrimitivesIfNecessary));
}