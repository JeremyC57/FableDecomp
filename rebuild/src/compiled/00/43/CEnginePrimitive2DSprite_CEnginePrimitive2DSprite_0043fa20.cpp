// Names are from Ego_r.pdb CEnginePrimitive2DSprite and CEnginePrimitiveThemeChannelDesc,
// Leaf: ??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@AAVCTexture@@W4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEK11@Z
// Cleanup: carries the copy owner's row-local model of CDraw2DText, CDrawAbilityButtons, CDrawCombatMultiplier, CDrawExperience,
//   CDrawFishingGame, CDrawGuildSeal, CDrawHealth, CDrawLetterBoxBlackBars, CDrawMeleeActionButtonEffects, CDrawPerceivers,
//   CDrawProjectileTargetingCentre, CDrawQuickAccessIcons, CDrawReceivedItems, CDrawScriptScreenText, CDrawSpiritScores,
//   CDrawSpiritsHealth, CDrawStamina, CDrawTargetInfo (shared headers exist; owner decision b8b2bf130d 'allow, mark for cleanup';
//   listed in LOCAL_MODEL_CLEANUP.tsv).
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ??0CEnginePrimitive2DSprite@@QAE@_KPBVC2DVector@@KPAXKKMMEEEEK11@Z to the Ego_r.pdb
//   + FableWin.pdb spelling ??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@AAVCTexture@@W4EEnginePrimitiveBlendMode@@W4E
//   EngineInterpolationSet@@MMEEEEK11@Z that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row
//   emits the body from the copy owner 0x00439070's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline +
//   address-of home); comdat_cmp IDENTICAL to 0x00439070's copy, grade MATCH.
// corroborated by landed006558CE. TextureFrame groups the adjacent BankIndex/Frame words;
// texture overloads clear them. The position overload represents ClipBox as two equal points.
// CEnginePrimitive2DSprite::CEnginePrimitive2DSprite -- initializes sprite wrapper metadata, box, blend parameters, and UV vectors; retail 0x0043fa20 length 0xa7. The shared internal sprite header is a distinct renderer object (0x8c); local wrapper fields follow constructor stores.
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES                
#include "engine/NPlayerGui_CDrawStatUpdates.h"
float __fastcall GFVXToAX(float x);
float __fastcall GFVYToAY(float y);
extern double VIRTUAL_SCREEN_WIDTH;
extern double VIRTUAL_SCREEN_HEIGHT;
namespace NPlayerGui {
class CDrawHealth : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };
class CDrawStamina : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };
class CDrawCombatMultiplier : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawSpiritsHealth : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawScreenFade : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawMoney : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawRenown : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawMorality : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawExperience : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawCrime : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawReceivedItems : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawFishingGame : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawAutoPickups : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawPerceivers : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawGuildSeal : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawQuickAccessIcons : public CDrawBase { public: virtual void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };
class CDrawScriptScreenText : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawTargetInfo : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawWorldTime : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawAbilityButtons : public CDrawBase { public: virtual void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };
class CDrawLetterBoxBlackBars : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawProjectileTargetingCentre : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawMeleeActionButtonEffects : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); void ClearEffects(); };
class CDrawSpiritScores : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDraw2DText : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
class CDrawMouseCursor : public CDrawBase { public: void Draw(const CEnginePrimitivePrepareInfo& info); };
}
using namespace NPlayerGui;
static long GNumberOfTimesDrawPreparePrimitivesForEngineHasBeenCalledBeforeUseProfileGammaShouldBeApplied;

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x0043FA20 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CEnginePrimitive2DSprite* ConstructOne(unsigned __int64 a0, const C2DVector& a1, EEngine2DLayer a2, CTexture& a3, EEnginePrimitiveBlendMode a4, EEngineInterpolationSet a5, float a6, float a7, unsigned char a8, unsigned char a9, unsigned char a10, unsigned char a11, unsigned long a12, const C2DVector& a13, const C2DVector& a14)
{
    return new CEnginePrimitive2DSprite(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
}
#pragma inline_depth()
}
