// CWorldMap::LoadRegion(long, ELoadType, bool) -- apply region effects, open level files and queue the region loader.
// Inline-budget: FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 (__forceinline _Construct) -- leaf unchanged (L13 and L14 both RELOCATION_MATCH); only the pick-any copies change: without it VC7.1 calls _Construct<CLevelFiles> from the push_back copy (62 v retail 0x0051AE60 106 bytes) and the _M_insert_overflow copy (254 v 0x0051A430 304), where retail and the landed owners expand the 28-byte copy (the owners use __forceinline _Construct / _Copy_Construct)
// Grade: RELOCATION_MATCH (fg.py, 2026-12-08 run 7, L14); pick-any copies all EQ
// Leaf: ?LoadRegion@CWorldMap@@QAEXJW4ELoadType@1@_N@Z
#define FABLE_RETAIL_CENVIRONMENT_SETREGIONTHEME_INLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#define FABLE_RETAIL_CENVIRONMENT_SETTHEMEWEIGHT
#define FABLE_RETAIL_CQUESTMANAGER_ONREGIONLOADED
#define FABLE_RETAIL_CAFILE_MODIFIEDTIME_WACKY
#define FABLE_RETAIL_CWORLDMAP_LOADLEVEL
#define FABLE_RETAIL_CVECTORMAP_ORDINARY_LOWERBOUND
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGFILTER_HASTC_EXTERNAL
#define FABLE_RETAIL_STLPORT_TREE_INSERT_BODY
#define FABLE_RETAIL_CVECTORMAP_SIZE_LOWERBOUND
#define FABLE_RETAIL_REGION_CONNECTIVITY_TYPES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CPLAYER_TYPED
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHING_NAVIGATION
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_REGION_LOADING_TYPES
#define FABLE_RETAIL_REGION_SERIALIZATION
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_SETASUSINGVILLAGETIME
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_ATTACHTOCAMERA
#define FABLE_RETAIL_CASYNCLOADINGMEMORYPOOL
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CCAMERA
#define FABLE_RETAIL_CTHING_CUTSCENEPAUSE
#define FABLE_RETAIL_CENVIRONMENT_THEMEWEIGHT
#define FABLE_RETAIL_CAFILE_MODIFIEDTIME
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOADED
#define FABLE_RETAIL_CWORLDMAP_THINGFILENAME
#define FABLE_RETAIL_CWADFILE
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CWADFile.h"
#include "engine/CIEngine.h"
#include "engine/CDisplayEngine.h"
#include "engine/CEnvironment.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CLevelLoader.h"
#include "engine/CQuestManager.h"
#include "engine/CCamera.h"
#include "engine/CTCBase.h"
#include "engine/CRegionDef.h"
#include "engine/CGameTimeManager.h"
#include "engine/C3DVector.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CAsyncLoadingMemoryPool.h"
#include "engine/ThingAlive.h"
#include "fable_game.h"
extern const CCharString MOUTH_DUMMY_OBJECT_NAME;
void CWorldMap::LoadRegion(long index,ELoadType load_type,bool load_navigation)
{
    CIEngine& engine=CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine();
    engine.SetMapVisibilityAllMaps(false);
    {
        CDefPointer<const CRegionDef> pregion_def=Regions[index].GetPRegionDef();
        if(pregion_def.Get()) {
            if(pregion_def->EnvironmentTheme>0) World.GetEnvironment().SetRegionTheme(pregion_def->EnvironmentTheme);
            if(pregion_def->InternalEnvironmentTheme>0) {
                for(long n=0;n<pregion_def->InternalLightingChannelCount;++n)
                    World.GetEnvironment().SetTheme(n+1,0,pregion_def->InternalEnvironmentTheme);
            }
            engine.SetSpotlightShadowMode(pregion_def->EnableSpotlightShadowMode);
            if(pregion_def->HasSea) engine.SetSeaBodyToRender(Regions[index].GetName());
            else engine.SetSeaBodyToRender("");
            if(IS_THING_ALIVE(PCameraRegionParticle)) PCameraRegionParticle->Kill(false);
            if(pregion_def->AttachToCameraFX>0) {
                C3DVector camera_pos=World.GetGameCamera()->GetRenderCamera(1.0f).PeekWorldPos();
                PCameraRegionParticle=CTCDParticleEmitter::Create(pregion_def->AttachToCameraFX,camera_pos,false);
                if(IS_THING_ALIVE(PCameraRegionParticle)) {
                    CTCDParticleEmitter* pparticle_driver;
                    if(PCameraRegionParticle->GetTC(&pparticle_driver)) {
                        pparticle_driver->AttachToCamera(8,0.0f);
                        PCameraRegionParticle->SetCutscenePauseBehaviour(CUTSCENE_BEHAVIOUR_NOT_PAUSED);
                    }
                }
            }
            if(IS_THING_ALIVE(PHeroBreathParticle)) PHeroBreathParticle->Kill(false);
            if(pregion_def->HeroBreathParticle>0) {
                CThingPlayerCreature* phero=World.PeekMyPlayer()->GetPControlledCreature();
                if(IS_THING_ALIVE(phero)) {
                    PHeroBreathParticle=CTCDParticleEmitter::Create(pregion_def->HeroBreathParticle,phero->GetPos(),false);
                    if(IS_THING_ALIVE(PHeroBreathParticle)) {
                        CTCDParticleEmitter* pparticle_driver;
                        if(PHeroBreathParticle->GetTC(&pparticle_driver))
                            pparticle_driver->AttachToThing(*phero,10,MOUTH_DUMMY_OBJECT_NAME,0,0.0f);
                    }
                }
            }
            World.GetGameTimeManager().SetAsUsingVillageTime(pregion_def->UseVillageTime);
        } else World.GetGameTimeManager().SetAsUsingVillageTime(false);
    }
    std::vector<CLevelLoader::CObject::CLevelFiles> level_files;
    const std::vector<long>& region_maps=Regions[index].GetMaps();
    for(long c1=0;c1<region_maps.size();++c1) {
        engine.SetMapVisibility(region_maps[c1],true);
        CWideString thing_filename=GetThingFilenameFromLevelFilename(Maps[region_maps[c1]].LevelName.ToWideString());
        CCountedPointer<CAFile> pmap_file;
        CCountedPointer<CAFile> pthing_file;
        Maps[index].LevStamp=CAFile::GetFileModifiedTimeAsSomeWackyWin32BigNumber(Maps[region_maps[c1]].LevelName.ToWideString());
        Maps[index].TngStamp=CAFile::GetFileModifiedTimeAsSomeWackyWin32BigNumber(thing_filename);
        if(UseLevelWADBank) {
            pmap_file.Reset(new CWADFile(*LevelWADBank,Maps[region_maps[c1]].LevelName.ToWideString(),FILE_ACCESS_READ,2));
            pthing_file.Reset(new CWADFile(*LevelWADBank,thing_filename,FILE_ACCESS_READ,2));
        } else {
            pmap_file.Reset(new CDiskFileWin32(Maps[region_maps[c1]].LevelName.ToWideString(),FILE_ACCESS_READ,2));
            pthing_file.Reset(new CDiskFileWin32(thing_filename,FILE_ACCESS_READ,2));
        }
        level_files.push_back(CLevelLoader::CObject::CLevelFiles());
        level_files.back().LevelID=region_maps[c1];
        level_files.back().PThingFile=pthing_file;
        level_files.back().PTopologyFile=pmap_file;
        if(load_navigation) level_files.back().PNavigationFile=pmap_file;
    }
    const std::vector<long>& visible_maps=Regions[index].GetVisMaps();
    for(long c1=0;c1<visible_maps.size();++c1) engine.SetMapVisibility(visible_maps[c1],true);
    CCountedPointer<CLevelLoader::CObject> pload_object=new CLevelLoader::CObject;
    std::set<CCharString> section_names=GetLoadableSections();
    pload_object->SetAsLoading(level_files,section_names,index);
    PLevelLoader->Add(pload_object);
    while(load_type==WAIT_FOR_LOAD && PLevelLoader->IsBusy()) {
        CAsyncLoadingMemoryPool::ProcessLoading();
        PLevelLoader->RunSuspendableProcess();
    }
    CQuestManager::Get().OnRegionLoaded(Regions[index].GetName());
}