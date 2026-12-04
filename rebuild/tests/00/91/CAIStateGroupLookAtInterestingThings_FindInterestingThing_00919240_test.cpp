#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAIBRAIN_CTOR_PASS23
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST


#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
// CAIStateGroup_LookAtInterestingThings::FindInterestingThing -- choose a nearby game object weighted by interest, or defer the next search
// Grade: RELOCATION_MATCH (508 retail bytes, 15 physical relocations).
// Retail: 00919240,508 bytes; private thiscall.
// Leaf: ?FindInterestingThing@CAIStateGroup_LookAtInterestingThings@@AAEPAVCThing@@XZ
// Flags: none
#define FABLE_RETAIL_FIND_INTERESTING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CWORLD
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_LookAtInterestingThings.h"
#include "engine/CAIBrain.h"
#include "engine/CInterestingToVillagersDef.h"
#include "engine/CTCInterestingToVillagers.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/C2DBoxI.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatRandom.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

#include "engine/CWorldMap.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CNavigatorManager.h"
#include "engine/CThingManager.h"

#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"
#include "engine/CEnginePrimitiveHandle.h"
#include <stdio.h>
#include <stdlib.h>
#include "engine/CDefString.h"
#include "engine/CBrainDef.h"
CAIBrain::CAIBrain(const CMainGameComponent&, CWorld&, CThingManager&, CPlayerManager&,
    CThingAICreature& creature,CDefPointer<const CBrainDef>) : Creature(creature) {}
NThingMap::CThingMap::~CThingMap() {}
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent) {}
CTCMapwho::CTCMapwho(CThing& parent) : CTCBase(parent),SearchID(0),InMapwho(false) {}
CTCMapwho::~CTCMapwho() {}
CTCInterestingToVillagers::CTCInterestingToVillagers(CThing& parent) : CTCBase(parent) {}
CTCInterestingToVillagers::~CTCInterestingToVillagers() {}
CSubDefClassBase::CSubDefClassBase() {}
CInterestingToVillagersDef::CInterestingToVillagersDef() : Interest(0) { IVRefCount=1; }
CInterestingToVillagersDef::~CInterestingToVillagersDef() {}
class SearchTarget : public CThingGameObject {
public:
    void install(CTCInterestingToVillagers& component) {
        std::pair<ETCInterfaceType,CTCBase*> entry(TCI_INTERESTING_TO_VILLAGERS,&component);
        Components.push_back(entry);
    }
    void flags(bool game_object,bool interesting) {
        ThingTypeFlags=game_object ? StatGetTypeFlags() : 0;
        UsingComponents[TCI_INTERESTING_TO_VILLAGERS]=interesting;
        IncludeInThingScans=true;
    }
};
static NThingMap::CThingMap* active_map;
static float random_choice, observed_total;
static CWorldMap world_map;
CThingManager::CThingManager(const CMainGameComponent& component,const CGameDefinitionManager& definition,
 CWorld& world,CPlayerManager& player,CNavigatorManager& navigator,unsigned long* seed,unsigned long,unsigned long,unsigned long)
 : CClassFactory(0),Component(component),DefinitionManager(definition),World(world),WorldMap(world_map),WorldSeed(seed),PlayerManager(player),NavigationManager(navigator) {}
CThingManager::~CThingManager() {}
CThingSearchTools::CThingSearchTools(CThingManager& manager,CWorldMap& world) : WorldMap(world),PThingMapManager(0),ThingManager(manager) {}
CThingSearchTools::~CThingSearchTools() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CAIStateGroupBase::CAIStateGroupBase() : PBrain(0),Terminated(false),Enabled(true) {}
CAIStateGroup_LookAtInterestingThings::CAIStateGroup_LookAtInterestingThings(): FrameToLook(-1) {}
CAIStateGroup_LookAtInterestingThings::~CAIStateGroup_LookAtInterestingThings() {}
static CThingSearchTools* tools;
static unsigned long seed;
static C3DVector position;
static long frame;
unsigned long* CAIStateGroupBase::GetPWorldSeed() const { return &seed; }
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const { return *tools; }
const C3DVector& CThing::GetPos() const { return position; }
long CWorld::GetFrame() { return frame; }
long CMainGameComponent::ConstantFPS;
unsigned long CThingSearchTools::NoLookups;
unsigned long CThingSearchTools::NoThingsScanned;
unsigned long CThingSearchTools::SearchID;
long NThingMap::MaxLayers = 1;
const NThingMap::CLayerInfo NThingMap::LayerInfo[1]={};
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI&,std::vector<NThingMap::CThingMap*>& maps)const { maps.clear(); if(active_map) maps.push_back(active_map); }
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap&,const C2DBoxI&) const { C2DBoxI box;box.TLX=box.TLY=0;box.BRX=box.BRY=1;return box; }
static CAIBrain* current_brain;
static CThing* observed;
static long observed_frame;
void CAIStateGroup_LookAtInterestingThings::Update() {
    PBrain = current_brain;
    observed = FindInterestingThing();
    observed_frame = FrameToLook;
}
struct InterestingScenario : CAIStateGroup_LookAtInterestingThings {
    void invoke() { Update(); }
};
struct FixtureClock : CMainGameComponent {
    static void set_fps(long value) { ConstantFPS = value; }
};
int main() {
    CGame game; CMainGameComponentInit init; CMainGameComponent component(game,init);
    CGameDefinitionManager definitions;
    CPlayerManager player;
    CNavigatorManager navigator;
    CWorld world;
    CThingManager manager(component,definitions,world,player,navigator,&seed,0,0,0);
    CThingSearchTools lookup(manager,world_map);
    tools=&lookup;
    CThingAICreature creature;
    CDefPointer<const CBrainDef> brain_def; CAIBrain brain(component,world,manager,player,creature,brain_def);
    InterestingScenario state;
    current_brain=&brain;
    FixtureClock::set_fps(30);
    NThingMap::CThingMap map;
    NThingMap::CMapwhoLevelInfo level = {};
    level.Extents.X=1; level.Extents.Y=1;
    map.MapwhoLevelInfo.push_back(level);
    std::vector<NThingMap::CThingMapCell> cells; NThingMap::CThingMapCell cell={0}; cells.push_back(cell); map.Cells.push_back(cells);
    SearchTarget target[3];
    CInterestingToVillagersDef definition[3];
    CTCInterestingToVillagers c0(target[0]), c1(target[1]), c2(target[2]);
    CTCInterestingToVillagers* tc[]={&c0,&c1,&c2};
    CTCMapwho w0(target[0]),w1(target[1]),w2(target[2]);
    CTCMapwho* who[]={&w0,&w1,&w2,&w0};
    NThingMap::CMapwhoNode nodes[4]={};
    for(unsigned i=0;i<4;++i) {
        nodes[i].PMapwho=who[i];
        if(i<3){
            nodes[i].PNext=&nodes[i+1];
            tc[i]->PDef.Object=&definition[i]; definition[i].AddRef();
            target[i].install(*tc[i]);
        }
    }
    unsigned cases=0;
    for(unsigned mask=0;mask<8;++mask) for(unsigned kind=0;kind<4;++kind)
    for(unsigned layout=0;layout<4;++layout) for(unsigned sample=0;sample<12;++sample) {
        active_map=layout ? &map : 0;
        map.Cells[0][0].PFirstNode=layout>=2 ? nodes : 0;
        nodes[1].PNext=layout==3 ? &nodes[2] : 0;
        float total=0; unsigned present[3],n=0;
        for(unsigned j=0;j<3;++j) {
            bool game=kind!=j;
            target[j].flags(game,(mask&(1<<j))!=0);
            definition[j].Interest=(float)(j==0 ? 0 : 2*j+1);
            if(layout>=2 && (j<2 || layout==3) && game && (mask&(1<<j))) {
                present[n++]=j; total+=definition[j].Interest;
            }
        }
        random_choice=(sample==11 ? total+1 : (sample==10 ? total : (float)sample));
        CThing* expected=0; float running=0;
        for(unsigned j=0;j<n;++j) {
            running+=definition[present[j]].Interest;
            if(random_choice<=running) { expected=&target[present[j]]; break; }
        }
        frame=(long)cases*7; seed=17UL+cases*41UL;
        unsigned long prior_seed=seed, expected_seed=seed;
        long expected_frame=observed_frame;
        if(!n) { unsigned long delay=GFRandom(120,&expected_seed); expected_frame=frame+(delay+240)*30; }
        observed_total=-1; state.invoke(); ++cases;
        if(observed!=expected || observed_frame!=expected_frame || seed!=(n?prior_seed:expected_seed) ||
           observed_total!=(n?total:-1) || CThingSearchTools::NoLookups!=cases ||
           CThingSearchTools::SearchID!=cases || CThingSearchTools::NoThingsScanned!=0) {
            printf("mismatch %u mask %u kind %u layout %u sample %u\n",cases,mask,kind,layout,sample); return 1;
        }
    }
    printf("00919240_TEST PASS %u cases\n",cases); return 0;
}
#include "engine/CCamera.h"
CInitBaseClass::CInitBaseClass() {}
CResource::CResource() {}
CGame::CGame() : CurrentGameComponent(0), Quit(false) {}
CMainGameComponent::CMainGameComponent(CGame& game,const CMainGameComponentInit&) : CGameComponent(game) {}
CGameComponent::CGameComponent(CGame& game) : Quit(false), Running(false), Game(game) {}
CMainGameComponentInit::CMainGameComponentInit() {}
CGameDefinitionManager::CGameDefinitionManager() {}
CClassFactory::CClassFactory(unsigned char) {}
CCharString::CCharString() : PStringData(0) {}
CWideString::CWideString() : PStringData(0) {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
long FABLE_FASTCALL GFROR13(unsigned long value) { return (value >> 13) | (value << 19); }
bool CThingFilter_HasTC::operator()(const CThing& thing) const { return thing.HasTC(Type); }

float FABLE_FASTCALL GFFloatRandom(float total,unsigned long* s) { if (s!=&seed) abort(); observed_total=total; return random_choice; }
C3DVector CWorld::GetGameLODCentre()const { abort(); }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject::~CBaseObject() { }
CCamera CWorld::GetCurrentRenderCamera()const { abort(); }
CCamera CWorld::GetCurrentRenderCamera(CInterpolationInfo const &)const { abort(); }
CCharString CTCInterestingToVillagers::GetClassTypeName()const { abort(); }
CCharString CTCMapwho::GetClassTypeName()const { abort(); }
CCharString const * CAIStateGroupBase::GetDebugText()const { abort(); }
CCharString::~CCharString() { }
CClassFactory::~CClassFactory() { }
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) { abort(); }
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &)const { abort(); }
CDefString CDefClassBase::GetInstantiationName()const { abort(); }
CDefinitionManager::~CDefinitionManager() { }
CFailedAllocationHandler::~CFailedAllocationHandler() { }
CGame::~CGame() { }
CGameComponent::~CGameComponent() { }
CGameDefinitionManager::~CGameDefinitionManager() { }
CIDrawEnvironment const * CWorld::DrawGetEnvironment()const { abort(); }
CIDrawWorld::~CIDrawWorld() { }
CIDrawWorldMap const * CWorld::DrawGetWorldMap()const { abort(); }
CInitBaseClass::~CInitBaseClass() { }
CMainGameComponent::~CMainGameComponent() { }
CMainGameComponentInit::~CMainGameComponentInit() { }
CProceduralTexture const * CWorld::DrawGetProceduralTexture()const { abort(); }
CResource::~CResource() { }
CResourceList::~CResourceList() { }
CTCBase::~CTCBase() { }
CThingManager & CWorld::GetThingManager() { abort(); }
CThingManager const & CWorld::PeekThingManager()const { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() { abort(); }
CWideString::~CWideString() { }
CWorld::~CWorld() { }
CWorldMap & CWorld::GetWorldMap() { abort(); }
CWorldMap const & CWorld::PeekWorldMap()const { abort(); }
EAIStateGroupType CAIStateGroupBase::GetStateGroupType()const { abort(); }
ETCInterfaceType CTCInterestingToVillagers::GetInterfaceType()const { abort(); }
ETCInterfaceType CTCMapwho::GetInterfaceType()const { abort(); }
bool CAIStateGroupBase::AllowPriorityOverlap() { abort(); }
bool CAIStateGroupBase::InitCreaturePosition() { abort(); }
bool CAIStateGroupBase::IsRunnable() { abort(); }
bool CAIStateGroupBase::IsStillValid()const { abort(); }
bool CAIStateGroupBase::IsTimingCritical()const { abort(); }
bool CAIStateGroup_LookAtInterestingThings::AllowPriorityOverlap() { abort(); }
bool CAIStateGroup_LookAtInterestingThings::InitCreaturePosition() { abort(); }
bool CAIStateGroup_LookAtInterestingThings::IsRunnable() { abort(); }
bool CDefClassBase::IsParentDef()const { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
bool CMainGameComponent::OnPostDeviceReset() { abort(); }
bool CMainGameComponent::Run(CGameComponent * *) { abort(); }
bool CResource::CanAbortResourceLoad(long)const { abort(); }
bool CResource::IsResourceLoaded()const { abort(); }
bool CResource::UnloadResource() { abort(); }
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
bool CTCBase::HasFrameUpdate()const { abort(); }
bool CTCBase::IsComponentSerialisable()const { abort(); }
bool CTCBase::IsCopyable()const { abort(); }
bool CTCBase::IsDriver()const { abort(); }
bool CTCBase::IsFreeForDeletion()const { abort(); }
bool CTCBase::IsSerialisableForHeroState()const { abort(); }
bool CTCBase::IsSerialiseCreatable()const { abort(); }
bool CTCBase::Validate(CCharString &)const { abort(); }
bool CThingCreatureBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
unsigned long CInterestingToVillagersDef::GetSizeofClass() { abort(); }
unsigned long CResource::GetDebugMemoryInUse()const { abort(); }
unsigned long CResource::GetUnloadableMemory()const { abort(); }
void CAIStateGroupBase::Cleanup() { abort(); }
void CAIStateGroupBase::InitStateGroup(CWorld const &,CThingAICreature &) { abort(); }
void CAIStateGroupBase::Initialise(CAIBrain &,CThingAICreature &,long,EScriptAIPriority,CCharString const &) { abort(); }
void CAIStateGroupBase::OnActivate() { abort(); }
void CAIStateGroupBase::OnReplace() { abort(); }
void CAIStateGroup_LookAtInterestingThings::InitStateGroup(CWorld const &,CThingAICreature &) { abort(); }
void CAIStateGroup_LookAtInterestingThings::OnReplace() { abort(); }
void CBaseObject::Validate()const { abort(); }
void CClass::Save(CCharString &) { abort(); }
void CClassFactory::AddNewClassType(CClassTypeInit const &) { abort(); }
void CClassFactory::OnCreateClass(CClass &) { abort(); }
void CClassFactory::OnDeleteClass(CClass &) { abort(); }
void CDefClassBase::AddSubDef(CCharString const &,long,long) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream &) { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::RemoveSubDef(CCharString const &) { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &)const { abort(); }
void CGameComponent::Init() { abort(); }
void CGameComponent::SetQuit() { abort(); }
void CGameDefinitionManager::InitAndCompile() { abort(); }
void CIVCountedPointeeBase::Delete()const { abort(); }
void CInterestingToVillagersDef::Copy(CDefClassBase const *) { abort(); }
void CInterestingToVillagersDef::Transfer(CPersistContext &) { abort(); }
void CMainGameComponent::ChangeTextureColourDepth(long) { abort(); }
void CMainGameComponent::OnPreDeviceReset() { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
void CResource::OnResourceLoaded() { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { abort(); }
void CTCBase::Copy(CTCBase const &) { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
void CTCInterestingToVillagers::OnInitialActivate() { abort(); }
void CTCMapwho::OnDie() { abort(); }
void CThingCreatureBase::OnHit(CHitParameters &) { abort(); }
void CThingGameObject::OnHit(CHitParameters &) { abort(); }
void CThingManager::OnCreateClass(CClass &) { abort(); }
void CThingManager::OnDeleteClass(CClass &) { abort(); }
void CWorld::Init() { abort(); }
void CWorld::LoadWorldFromFile(CAFile &,long) { abort(); }
void CWorld::PostInit(CDisplayEngine &) { abort(); }
void CWorld::PostLoadInit() { abort(); }
void CWorld::PreparePrimitivesForEngine(CEnginePrimitivePrepareInfo const &) { abort(); }
void CWorld::Uninitialise() { abort(); }