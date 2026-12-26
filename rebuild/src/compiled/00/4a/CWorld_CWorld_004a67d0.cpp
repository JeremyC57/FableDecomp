// CWorld::CWorld(const CWorldInit& init) -- Retail: Fable.exe (TLC, VC7.1) function @ 0x004A67D0.
// Leaf: ??0CWorld@@QAE@ABVCWorldInit@@@Z
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#define FABLE_RETAIL_CWORLD_TYPED_SAVE
#define FABLE_RETAIL_CWORLD_TYPED_REGIONLOAD
#define FABLE_RETAIL_CWORLD_ATMOSBANKLIST
#define FABLE_RETAIL_CWORLD_LOAD_ORIGINAL
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_CIDRAWWORLD_INLINE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#define FABLE_RETAIL_CGAMETIMEMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_VIRTUALS
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_IMPLICIT_DTOR
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
#define FABLE_RETAIL_CWORLDMAP_CTOR
#define FABLE_RETAIL_CENVIRONMENT_CTOR
#define FABLE_RETAIL_CFACTIONMANAGER_CTOR
#define FABLE_RETAIL_CCOMBATMANAGER_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_NCAMERAMODES_CBASE_MEMBERS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CTOR
#define FABLE_RETAIL_CGAMECAMERABASE_RENDER
#define FABLE_RETAIL_CGAMECAMERABASE_CTOR
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CBULLETTIMEMANAGER_CTOR
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_CTOR
#define FABLE_RETAIL_CMANAGER_WORLDINIT
#define FABLE_RETAIL_CCREATUREACTIONBASE_STATREGISTER
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CMESHDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CMESHBANKMANAGER_MESHDATABANK_POINTER_DTOR_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CMESHDATABANK_RESET_SIZE_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
class CThing;
#include "engine/CMeshBankManager.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIDrawWorld.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/C2DBoxI.h"
#include "engine/CWorldMap.h"
#include "engine/CGameTimeManager.h"
#include "engine/CEnvironment.h"
#include "engine/CGameNavigatorManagerExternalInterface.h"
#include "engine/CNavigatorManager.h"
#include "engine/CClassTypeInit.h"
#include "engine/CFactionManager.h"
#include "engine/CCombatManager.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CGameCameraManager.h"
#include "engine/CGameCameraBase.h"
#include "engine/CBulletTimeManager.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CScriptConversationManager.h"
#include "engine/CSkeletalMorphResourceManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSystemManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NSpeechGainManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CThingManager.h"
#include "engine/CAtmosProcess.h"
#include "engine/CMeshDataBank.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CMusicManager.h"
#include "engine/CWorldInit.h"

double __fastcall GFGetTime();                                // 0x009E1BC0

CWorld::CWorld(const CWorldInit& init)
    : Component(*init.Component), PlayerManager(init.PlayerManager), DefinitionManager(*init.DefinitionManager),
      PCurrentGameCamera(0), PAnimationManager(0),
      JustLoaded(false), ConsolePauseAtFrameNumber(0), FrameStarted3DRendering(0),
      LastUpdateTimeLength(0.05f), LastUpdateTime(0.0), CountdownTimer(0),
      Paused(false), SlowMotion(false), ShowDebugText(false), ShowFPSText(false), ShowProfileText(false),
      CreatureGenerationDisabledGroups(0),
      CreatureGenerationEnabled(true), TeleportingEnabled(true), ExperienceSpendingEnabled(true), SavingEnabled(true),
      DontPopulateNextLoadedRegion(false), HeroSleepingEnabled(true), MapTableShowQuestCardsOnUsed(true),
      ScreenToFadeInOnNextRegionChange(true), DoneExtraFrameUpdateBeforeRegionLoadScreenFadeIn(false),
      MiniMapEnabled(true), MiniMapActiveBeforeDisabled(true), RegionLoadDisplayRegionName(true),
      GuildMasterMessagesEnabled(true), SummonerDeathExplosionAffectsHero(true), WaitingForInventoryTutorialToFinish(false),
      HeroInformationScreenModeAfterTutorial((EPlayerMode)0), FrameCachedLODCentre(-1), SaveGameLoadStatus((ESaveGameLoadStatus)0),
      AutoSaveLocked(false), SerialisingAboutToLoadHeroState(false), SerialisingHeroState(false),
      SerialisingNonPersistentQuestItems(true), RegionLoadStatus((ERegionLoadStatus)0), RegionLoadStartPos(0.0f, 0.0f, 0.0f),
      RegionLoadStartAngleXY(0.0f), PreviousRegion(0), NumberOfTimesFreezeControlsModeAddedDuringRegionLoad(0),
      RegionLoadViaTeleporter(false), RegionLoadViaDoor(false), PutIntoPauseModeOnRegionChange(false),
      DisplayMiniMapOnRegionLoad(true), RegionLoadWaitingForConfirmation(false), RegionLoadScreenFullyFaded(false),
      RegionLoadScreenWasFadedOut(false), WaitingForResetToFrontEndConfirmation(false),
      MostRecentSaveType((ESaveType)0), MostRecentSaveTypeBeforeManualSave((ESaveType)0), AutoSaveCheckPointExists(false), SaveGameMarkerPos(0.0f, 0.0f, 0.0f),
      SaveGameMarkerAngleXY(0.0f), GuildSealRecallPos(0.0f, 0.0f, 0.0f), GuildSealRecallAngleXY(0.0f),
      WeatherMaskingPrimitivesSent(false), PlayerSpawnStatus((EPlayerSpawnStatus)0), VillagerReactionDebug(0),
      HasInitialisedStartTime(false)
{
    StartTime = GFGetTime();
    TimePlayed = 0.0;
}