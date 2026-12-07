#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWORLDMAP_PLAYERPOSITION_PASS27
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_MINIMAP_GRID_FIXTURE_PASS31
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENTINIT_INLINE_CTOR_DTOR
#define FABLE_RETAIL_CWORLDMAP_CTOR
#define FABLE_RETAIL_CDRAWMAPINFO_PASS23
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDISKFILEWIN32_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#include <stdio.h>
#include <stdlib.h>
// 00642aa0 CMinimapData::PopulateMinimapThemeList
// Flags: default
// Leaf: ?PopulateMinimapThemeList@CMinimapData@@QAEXABVCWorldMap@@J@Z
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_C3DCOORDI_CTOR_WEATHER_PASS29
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_CLIPTO_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_MINIMAP_COORD_COPY_PASS31
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_EDGES
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_CENTRE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CLIPTO
#define FABLE_RETAIL_CWORLDMAP_COORDCONVERT
#define FABLE_RETAIL_CENGINETHEMEDEF
#define FABLE_RETAIL_CMINIMAPDATA_PEEKDEFS
#define FABLE_RETAIL_CMAP
#define FABLE_RETAIL_CMAP_WORLDACCESSORS
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_C2DBOXI_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMap.h"
#include "engine/CEngineThemeDef.h"
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CMinimapData.h"
#include "engine/C3DCoordI.h"


void CMinimapData::PopulateMinimapThemeList(const CWorldMap& worldMap, long mapIndex)
{
    long themeType = 0;
    long themeStr = 0;
    C3DVector themePos(0, 0, 0);
    C3DVector tempPos(0, 0, 0);
    CDefPointer<const CEngineThemeDef> themeDef;
    C2DCoordI pos(0, 0);
    const C2DExtentsI& mapSize = GetMinimapExtents();
    MinimapTheme eType;
    for (pos.Y = 0; pos.Y < mapSize.Y; ++pos.Y) {
        for (pos.X = 0; pos.X < mapSize.X; ++pos.X) {
            tempPos.Initialise((float)pos.X, (float)pos.Y, 0);
            themePos = worldMap.ConvertLocalCoordsToWorldMapCoords(mapIndex, tempPos);
            themeType = worldMap.GetStrongestEngineThemeAt(themePos, themeStr);
            PeekDefinitionManager().GetDef(themeType, &themeDef);
            switch (themeDef->MinimapTheme) {
            case MINIMAP_THEME_TYPE_GRASS: eType = MinimapTheme_Grass; break;
            case MINIMAP_THEME_TYPE_WATER: eType = MinimapTheme_Water; break;
            case MINIMAP_THEME_TYPE_SNOW: eType = MinimapTheme_Snow; break;
            case MINIMAP_THEME_TYPE_CLIFF: eType = MinimapTheme_Cliff; break;
            case MINIMAP_THEME_TYPE_EARTH: eType = MinimapTheme_Earth; break;
            case MINIMAP_THEME_TYPE_FOLIAGE: eType = MinimapTheme_Foliage; break;
            case MINIMAP_THEME_TYPE_WOOD: eType = MinimapTheme_Wood; break;
            default: eType = MinimapTheme_None; break;
            }
            SetMinimapThemeValue(pos, eType);
        }
    }
    std::vector<CThingBuilding*> buildingList;
    C2DCoordI clipMapOrigin(worldMap.PeekMap(mapIndex).GetWorldPosition());
    C2DExtentsI clipMapSize(worldMap.PeekMap(mapIndex).GetWorldSizeX(),
                            worldMap.PeekMap(mapIndex).GetWorldSizeY());
    C2DBoxI clipBox(clipMapOrigin, clipMapSize);
    CMainGameComponent::Get()->GetWorld().PeekThingSearchTools().GetAllThings<CThingBuilding, std::vector<CThingBuilding*>, CThingFilter_OverlappingArea>(CThingFilter_OverlappingArea(clipBox), buildingList);
    std::vector<CThingBuilding*>::iterator bit;
    CThingBuilding* pBuilding = 0;
    C3DVector fPos(0, 0, 0);
    C3DCoordI iPos(0, 0, 0);
    float fRad = 0;
    long iRad = 0;
    for (bit = buildingList.begin(); bit != buildingList.end(); ++bit) {
        pBuilding = *bit;
        if (pBuilding->GetPhysicsTC()) {
            pBuilding->GetPhysicsTC()->GetBoundingInfo(fPos, fRad);
            iPos.Initialise((long)fPos.X, (long)fPos.Y, (long)fPos.Z);
            iRad = (long)fRad;
            C2DBoxI iBox(iPos, iRad);
            iBox.ClipTo(clipBox);
            C2DCoordI iBoxTLWorld = iBox.GetTLPos();
            C2DCoordI iBoxBRWorld = iBox.GetBRPos();
            C2DCoordI iBoxTLMap = worldMap.ConvertWorldMapCoordsToLocalCoords(mapIndex, iBoxTLWorld);
            C2DCoordI iBoxBRMap = worldMap.ConvertWorldMapCoordsToLocalCoords(mapIndex, iBoxBRWorld);
            long xMin = iBoxTLMap.X;
            long yMin = iBoxTLMap.Y;
            long xMax = iBoxBRMap.X;
            long yMax = iBoxBRMap.Y;
            long x = 0, y = 0;
            C3DCoordI coord(0, 0, 0);
            C2DCoordI buildingPos(0, 0);
            for (y = yMin; y < yMax; ++y) {
                for (x = xMin; x < xMax; ++x) {
                    coord.Initialise(x, y, 0);
                    C3DVector worldPos = worldMap.ConvertLocalCoordsToWorldMapCoords(mapIndex, coord.ToC3DCoordF());
                    worldPos.Z = worldMap.GetGroundSizeZAt(worldPos);
                    C3DVector To, From;
                    To.Initialise(worldPos.X, worldPos.Y, worldPos.Z);
                    From.Initialise(worldPos.X, worldPos.Y, worldPos.Z + 100.0f);
                    coord.Initialise(x, y, 0);
                    CMeshIntersectionData data;
                    CPhysicsMeshObject object = pBuilding->GetPhysicsTC()->GetPhysicsMeshObject();
                    if (object.GetPointIntersectionFromTo(From, To, data)) {
                        buildingPos.Initialise(coord.X, coord.Y);
                        SetMinimapThemeValue(buildingPos, MinimapTheme_Building);
                    }
                }
            }
        }
    }
}

#include "engine/CDrawMapInfo.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CCamera.h"
#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"
#include "engine/CThingManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CNavigatorManager.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"

#define CHECK(x) do { if (!(x)) { printf("fail line %d\n",__LINE__); exit(1); } } while (0)
static CGameDefinitionManager* definitions;
static CWorldMap* testWorldMap;
static CMap* testMap;
static CWorld* testWorld;
static CThingBuilding* solid;
static CThingBuilding* noPhysics;
static CEngineThemeDef* themes[9];
static int scene, mapLookups, intersections, overlays, totalCases;
static unsigned meshCounter;
static const long mapID = 71;
static float centerX, centerY, radius;
static const int width=8,height=5;
void CMinimapData::SetMinimapExtents(const C2DExtentsI& size) {
    MinimapExtents=size;
    for (long i=0;i<size.X*size.Y;++i) MinimapThemeList.push_back(MinimapTheme_MaxThemes);
}
CMinimapData::MinimapTheme CMinimapData::GetMinimapThemeValue(const C2DCoordI& p) const {
    return MinimapThemeList[p.X+p.Y*MinimapExtents.X];
}
class ThemeFixture : public CEngineThemeDef {
public:
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(ThemeFixture); }
};
class BuildingFixture : public CThingBuilding {
public:
    void SetPhysics(CTCPhysicsBase* p) {PhysicsTC=p;}
};
class PhysicsFixture : public CTCPhysicsBase {
public:
    PhysicsFixture(CThing& thing):CTCPhysicsBase(thing){}
    CCharString GetClassTypeName() const { abort(); }
};
CGame::CGame() {}
CGame::~CGame() {}
CGameComponent::CGameComponent(CGame& g):Game(g) {}
CGameComponent::~CGameComponent(){}
CMainGameComponent* CMainGameComponent::PMainGameComponent=0;
CMainGameComponent::CMainGameComponent(CGame& g,const CMainGameComponentInit&):CGameComponent(g),PWorld(testWorld) {PMainGameComponent=this;}
CMainGameComponent::~CMainGameComponent(){PMainGameComponent=0;}
const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const { return *definitions; }
CWorldMap::CWorldMap(const CMainGameComponent& c, CWorld& w,const C2DBoxI&,unsigned long):World(w),Component(c),Granularity(1),GranularityShift(0) {}
CWorldMap::~CWorldMap(){}
CMap::CMap(const CGameDefinitionManager& defs,CWorld& w,unsigned long* seed,long,const C2DBoxI& area,CAFile&,CASuspendableProcess*) : DefinitionManager(defs),World(w),WorldSeed(seed),WorldSizeX(area.BRX-area.TLX),WorldSizeY(area.BRY-area.TLY),WorldPos(area.TLX,area.TLY) {}
const CMap& CWorldMap::PeekMap(long m) const { CHECK(m==mapID); ++mapLookups;return *testMap;}
C3DVector CWorldMap::ConvertLocalCoordsToWorldMapCoords(long m,const C3DVector& p) const {CHECK(m==mapID && p.Z==0);return C3DVector(p.X+17,p.Y+27,3);}
C2DCoordI CWorldMap::ConvertWorldMapCoordsToLocalCoords(long m,const C2DCoordI& p) const { CHECK(m==mapID);return C2DCoordI(p.X-17,p.Y-27);}
long CWorldMap::GetStrongestEngineThemeAt(const C3DVector& p,long& strength)const {
    int index=(int)(p.X-17)+width*(int)(p.Y-27);
    if(index>0)CHECK(strength==index+8);
    strength=index+9;
    if(index%13==12)return 0;
    if(index%13==11)return 1;
    return index%13+1;
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long idx) const {
    CDefPointer<const CDefClassBase> result;
    if(idx<=9) {
        result.Object=themes[idx-1]; result.Object->AddRef();

    }
    return result;
}
float CWorldMap::GetGroundSizeZAt(const C3DVector& p) const { CHECK(p.Z==3);return p.X+2*p.Y; }
void CTCPhysicsBase::GetBoundingInfo(C3DVector& c,float& rad)const { c.Initialise(centerX,centerY,8.5f);rad=radius; }
CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const { ++meshCounter;return CPhysicsMeshObject(); }
bool CPhysicsMeshObject::GetPointIntersectionFromTo(const C3DVector& from,const C3DVector& to,CMeshIntersectionData&) const {
    CHECK(from.X==to.X && from.Y==to.Y && to.Z==to.X+2*to.Y && from.Z==to.Z+100.0f);
    ++intersections;return ((int)from.X+2*(int)from.Y+scene)%3==0;
}
bool CThingFilter_OverlappingArea::operator()(const CThing&) const {
    CHECK(Area.TLX==17 && Area.TLY==27 && Area.BRX==17+width && Area.BRY==27+height);
    return true;
}
template<class T,class V,class F> void CThingSearchTools::GetAllThings(const F& filter,V& list) const {
    CHECK(filter(*solid));
    ++overlays;
    if(scene&1)list.push_back(noPhysics);
    if(scene&2)list.push_back(solid);
}
CGameDefinitionManager::CGameDefinitionManager(){}
CGameDefinitionManager::~CGameDefinitionManager(){}
CClassFactory::CClassFactory(unsigned char) {}
CThingManager::CThingManager(const CMainGameComponent& c,const CGameDefinitionManager& dm,CWorld& w,CPlayerManager& p,CNavigatorManager& nav,unsigned long* seed,unsigned long,unsigned long,unsigned long) : CClassFactory(0),Component(c),DefinitionManager(dm),World(w),WorldMap(*testWorldMap),PlayerManager(p),NavigationManager(nav),WorldSeed(seed) {}
CThingSearchTools::CThingSearchTools(CThingManager& m,CWorldMap& w): WorldMap(w),PThingMapManager(0),ThingManager(m){}
CResource::CResource() { IVRefCount=1; }
CTCBase::CTCBase(CThing& t): ParentThing(&t) {}
CTCPhysicsBase::CTCPhysicsBase(CThing& t):CTCBase(t){}
CBaseObject::CBaseObject():IntelligentPointer(0){}
CCharString::CCharString():PStringData(0){}
template<class T> boost::scoped_ptr<T>::~scoped_ptr() {}
int main() {
    CGameDefinitionManager manager;definitions=&manager;
    CWorld world;testWorld=&world;
    CGame game;CMainGameComponentInit init;CMainGameComponent component(game,init);
    C2DBoxI extent(17,27,17+width,27+height);
    CWorldMap worldMap(component,world,extent,1);testWorldMap=&worldMap;
    CDiskFileWin32 file;unsigned long seed=1;CMap map(manager,world,&seed,0,extent,file,0);testMap=&map;
    CPlayerManager players;CNavigatorManager nav;
    CThingManager things(component,manager,world,players,nav,&seed,0,0,0);
    CThingSearchTools search(things,worldMap);world.PThingSearchTools_ptr=&search;
    BuildingFixture without,with;PhysicsFixture physics(with);with.SetPhysics(&physics);without.SetPhysics(0);
    solid=&with;noPhysics=&without;
    ThemeFixture defs[9];
    for(int i=0;i<9;++i){themes[i]=&defs[i];defs[i].MinimapTheme=(EMinimapThemeType)i;}
    const int mapped[]={0,1,6,4,5,2,7,3,0,0,0,0,0};
    for(scene=0;scene<256;++scene){
        CMinimapData grid;
        int sx=scene&4?0:width, sy=scene&8?0:height;
        centerX=(scene&16)?17.5f:23.5f;centerY=(scene&32)?27.5f:30.5f;radius=2.75f;
        if(scene&64) centerX += scene&16 ? -12 : 12;
        if(scene&128) centerY += scene&32 ? -12 : 12;
        grid.SetMinimapExtents(C2DExtentsI(sx,sy));
        // The caller's map extents always correspond to the current map.
        if(!sx || !sy){if(scene&2)continue;}
        ++totalCases;intersections=overlays=mapLookups=0;meshCounter=0;
        grid.PopulateMinimapThemeList(worldMap,mapID);
        CHECK(overlays==1 && mapLookups==3 && meshCounter==(unsigned)intersections);
        int expectedCount=0;
        for(int y=0;y<sy;++y)for(int x=0;x<sx;++x){
            int wx=x+17,wy=y+27;
            bool inBox=(scene&2) && wx>=int(centerX)-2 && wx<int(centerX)+2 && wy>=int(centerY)-2 && wy<int(centerY)+2;
            if(inBox) ++expectedCount;
            int expected=inBox && (wx+2*wy+scene)%3==0 ? 8 : mapped[(x+width*y)%13];
            CHECK(grid.GetMinimapThemeValue(C2DCoordI(x,y))==expected);
        }
        CHECK(intersections==expectedCount);
        for(int j=0;j<9;++j) CHECK(defs[j].GetRefCount()==1);
    }
    CHECK(totalCases==160);
    puts("00642aa0_TEST PASS");return 0;
}

#include "engine/CFileInformation.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/ECollideType.h"
#include "engine/CDefString.h"

CPhysicsMeshObject::~CPhysicsMeshObject() {}
CInitBaseClass::CInitBaseClass() : Valid(false) {}
CInitBaseClass::~CInitBaseClass() {}
void CGameComponent::SetQuit() { abort(); }
void CGameComponent::Init() { abort(); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
bool CMainGameComponent::OnPostDeviceReset() { abort(); }
void CMainGameComponent::OnPreDeviceReset() { abort(); }
void CMainGameComponent::ChangeTextureColourDepth(long) { abort(); }
bool CMainGameComponent::Run(CGameComponent * *) { abort(); }
long CWorldMap::DrawGetFrame() const { abort(); }
bool CWorldMap::DrawFindLastUnblockedThemePositionAndReportCollision(C3DVector const &,C3DVector const &,C3DVector &) const { abort(); }
bool CWorldMap::DrawFindLastUnblockedGroundPositionAndReportCollision(C3DVector const &,C3DVector const &,C3DVector &) const { abort(); }
long CWorldMap::DrawGetMyPlayerMapNumber() const { abort(); }
C3DVector CWorldMap::DrawConvertWorldMapCoordsToLocalCoords(long,C3DVector const &) const { abort(); }
float CWorldMap::DrawGetSizeZAt(C3DVector const &,float) const { abort(); }
bool CWorldMap::DrawIsPosInMap(C3DVector const &) const { abort(); }
long CWorldMap::DrawGetGranularity() const { abort(); }
C2DBoxI CWorldMap::DrawGetDimensions() const { abort(); }
CDrawMapInfo CWorldMap::DrawGetMapInfo(long) const { abort(); }
long CWorldMap::DrawGetNoMaps() const { abort(); }
long CWorldMap::AllocateNewMap() { abort(); }
void CWorldMap::LoadScriptBrushesFromFile(long,CCountedPointer<CAFile>) { abort(); }
void CWorldMap::HeightAreaChanged(C2DBoxI const *) { abort(); }
void CWorldMap::Update() { abort(); }
std::set<CCharString,std::less<CCharString>,std::allocator<CCharString> > CWorldMap::GetLoadableSections() const { abort(); }
bool CWorldMap::IsPosChangeable(C2DCoordI const &) const { abort(); }
bool CWorldMap::IsMapChangeable(long) const { abort(); }
C2DCoordI CWorldMap::GetMapPos(long) const { abort(); }
void CWorldMap::PostRegionLoad(long) { abort(); }
void CWorldMap::GetAllLoadedMapsInArea(C2DBoxI const &,std::vector<unsigned long,std::allocator<unsigned long> > &) const { abort(); }
void CWorldMap::GetAllMapsInArea(C2DBoxI const &,std::vector<unsigned long,std::allocator<unsigned long> > &) const { abort(); }
CMap & CWorldMap::GetMap(long) { abort(); }
long CWorldMap::GetMapNumberAt(C2DCoordI const &) const { abort(); }
long CWorldMap::GetMapNumberAt(C3DVector const &) const { abort(); }
CMap const & CWorldMap::PeekMapAt(C2DCoordI const &) const { abort(); }
CMap & CWorldMap::GetMapAt(C2DCoordI const &) { abort(); }
C2DBoxI const & CWorldMap::GetDimensions() const { abort(); }
long CWorldMap::GetGranularity() const { abort(); }
bool CWorldMap::IsMapUsed(long) const { abort(); }
bool CWorldMap::IsMapLoaded(long) const { abort(); }
void CWorldMap::ForceUnload(long) { abort(); }
void CWorldMap::ForceLoad(long) { abort(); }
void CWorldMap::PostLoadTopology(long) { abort(); }
void CWorldMap::LoadTopologyFromFile(long,CCountedPointer<CAFile>,CASuspendableProcess &) { abort(); }
void CWorldMap::RemoveLevel(long) { abort(); }
void CWorldMap::SaveToFile(CAFile &) { abort(); }
void CWorldMap::LoadFromFile(CAFile &,long) { abort(); }
void CWorldMap::DeleteAllRegions() { abort(); }
void CWorldMap::DeleteAllLevels() { abort(); }
CIDrawWorldMap::~CIDrawWorldMap() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CIDrawMap::~CIDrawMap() {}
CBaseClass::CBaseClass() {}
void CGameDefinitionManager::InitAndCompile() { abort(); }
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
CDefinitionManager::~CDefinitionManager() {}
CResourceList::~CResourceList() {}
CFailedAllocationHandler::~CFailedAllocationHandler() {}
void CClassFactory::OnDeleteClass(CClass &) { abort(); }
void CClassFactory::OnCreateClass(CClass &) { abort(); }
void CClassFactory::AddNewClassType(CClassTypeInit const &) { abort(); }
CClassFactory::~CClassFactory() {}
void CThingManager::OnDeleteClass(CClass &) { abort(); }
void CThingManager::OnCreateClass(CClass &) { abort(); }
CThingManager::~CThingManager() {}
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::UnloadResource() { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }
CResource::~CResource() {}
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::Validate(CCharString &) const { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::Copy(CTCBase const &) { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::FrameUpdate() { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
CTCBase::~CTCBase() {}
void CTCPhysicsBase::UpdateOldPos() { abort(); }
void CTCPhysicsBase::UpdateOldRHSet() { abort(); }
void CTCPhysicsBase::UpdateInterpolation() { abort(); }
CThingPhysicsMeshInfo const * CTCPhysicsBase::GetPhysicsMeshInfo() const { abort(); }
bool CTCPhysicsBase::HasCollidedWithLandscapeAt(C3DVector const &,CPhysicsCollideResponse &) const { abort(); }
bool CTCPhysicsBase::HasCollidedWithThingAt(CTCPhysicsBase const &,C3DVector const &,CPhysicsCollideResponse &) const { abort(); }
bool CTCPhysicsBase::HasCollidedWithThingFromTo(CTCPhysicsBase const &,C3DVector const &,C3DVector const &,CPhysicsCollideResponse &) const { abort(); }
void CTCPhysicsBase::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const { abort(); }
bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const { abort(); }
void CTCPhysicsBase::Move() { abort(); }
void CTCPhysicsBase::SetScaleFromOwner() { abort(); }
void CTCPhysicsBase::SetPhysicsMeshBankIndex(long) { abort(); }
void CTCPhysicsBase::SetAsPushableByHero(bool) { abort(); }
bool CTCPhysicsBase::IsPushableByHero() const { abort(); }
void CTCPhysicsBase::ApplyControlledAcceleration(C3DVector const &,float) { abort(); }
void CTCPhysicsBase::ApplyControlledImpulse(C3DVector const &) { abort(); }
void CTCPhysicsBase::ResetInterpolation() { abort(); }
float CTCPhysicsBase::GetRenderZOffset(float) const { abort(); }
void CTCPhysicsBase::SetRHSetAsFlushOnGround() { abort(); }
void CTCPhysicsBase::SetRHSetAsFlushOnNormal(C3DVector const &) { abort(); }
C3DVector CTCPhysicsBase::GetImpulse() const { abort(); }
void CTCPhysicsBase::SetRHSet(CRightHandedSet const &) { abort(); }
void CTCPhysicsBase::SetFacingAnglesFromRHSet(CRightHandedSet const &) { abort(); }
CRightHandedSet const & CTCPhysicsBase::GetLastRHSet() const { abort(); }
CRightHandedSet const & CTCPhysicsBase::GetRHSet() const { abort(); }
CRightHandedSet CTCPhysicsBase::GetRHSet(float) const { abort(); }
C3DVector CTCPhysicsBase::GetFacingVector() const { abort(); }
C3DVector CTCPhysicsBase::GetFacingVector(float) const { abort(); }
void CTCPhysicsBase::SetFacingAngleXZ(float) { abort(); }
void CTCPhysicsBase::SetFacingAngleYZ(float) { abort(); }
void CTCPhysicsBase::SetFacingAngleXY(float) { abort(); }
float CTCPhysicsBase::GetFacingAngleXZ() const { abort(); }
float CTCPhysicsBase::GetFacingAngleYZ() const { abort(); }
float CTCPhysicsBase::GetFacingAngleXY() const { abort(); }
bool CTCPhysicsBase::IsPhysicsMeshImpassable() const { abort(); }
bool CTCPhysicsBase::IsExcludingCreatures() const { abort(); }
bool CTCPhysicsBase::CanInteractWithThings() const { abort(); }
bool CTCPhysicsBase::CanCollideWithLandscape() const { abort(); }
bool CTCPhysicsBase::CanCollideWithThingsOneWay() const { abort(); }
bool CTCPhysicsBase::CanCollideWithThings() const { abort(); }
bool CTCPhysicsBase::IsOnGroundSurface() const { abort(); }
bool CTCPhysicsBase::IsOnMeshSurface() const { abort(); }
bool CTCPhysicsBase::IsOnAnyStationarySurface() const { abort(); }
bool CTCPhysicsBase::IsOnAnySurface() const { abort(); }
bool CTCPhysicsBase::IsImmoveable() const { abort(); }
bool CTCPhysicsBase::IsAngledWithGround() const { abort(); }
bool CTCPhysicsBase::IsAffectedByWind() const { abort(); }
bool CTCPhysicsBase::IsAffectedByAir() const { abort(); }
bool CTCPhysicsBase::IsAffectedByGravity() const { abort(); }
bool CTCPhysicsBase::IsAlwaysFacingMovementDirection() const { abort(); }
void CTCPhysicsBase::OnAddedToUpdateList() { abort(); }
void CTCPhysicsBase::OnDroppedFromUpdateList() { abort(); }
void CTCPhysicsBase::ReturnToDefaultInteractionFlags() { abort(); }
void CTCPhysicsBase::SetInteractionFlags(long) { abort(); }
bool CTCPhysicsBase::HasNavigationLayers() const { abort(); }
bool CTCPhysicsBase::IsNavigationEnabled() const { abort(); }
void CTCPhysicsBase::EnableNavigator(bool) { abort(); }
bool CTCPhysicsBase::IsGravityEnabled() const { abort(); }
void CTCPhysicsBase::EnableGravity(bool) { abort(); }
bool CTCPhysicsBase::IsPhysicsEnabled() const { abort(); }
void CTCPhysicsBase::EnablePhysics(bool) { abort(); }
void CTCPhysicsBase::ResetMovementState() { abort(); }
void CTCPhysicsBase::SetForcedToMovePos(C3DVector const &,bool) { abort(); }
void CTCPhysicsBase::SetPositionToNavigateTo(C3DVector const &) { abort(); }
void CTCPhysicsBase::ResetRHSet(CRightHandedSet const &) { abort(); }
void CTCPhysicsBase::ResetPosition(C3DVector const &) { abort(); }
void CTCPhysicsBase::SetPosition(C3DVector const &) { abort(); }
C3DVector CTCPhysicsBase::GetOffsetVector3D() const { abort(); }
C2DVector CTCPhysicsBase::GetOffsetVector() const { abort(); }
bool CTCPhysicsBase::IsCopyable() const { abort(); }
bool CTCPhysicsBase::IsComponentSerialisable() const { abort(); }
ETCInterfaceType CTCPhysicsBase::GetInterfaceType() const { abort(); }
bool CTCPhysicsBase::IsSerialisableForHeroState() const { abort(); }
void CTCPhysicsBase::FrameUpdate() { abort(); }
bool CTCPhysicsBase::HasFrameUpdate() const { abort(); }
void CTCPhysicsBase::InitialActivate() { abort(); }
void CTCPhysicsBase::OnCreate() { abort(); }
void CTCPhysicsBase::ConstructFromParams(CTCParamsBase const &) { abort(); }
void CTCPhysicsBase::OnSerialise(CPersistContext &,bool) { abort(); }
CTCPhysicsBase::~CTCPhysicsBase() {}
void CBaseObject::Validate() const { abort(); }
CBaseObject::~CBaseObject() {}
CWorld::~CWorld() {}
CDiskFileWin32::~CDiskFileWin32() {}
CThingSearchTools::~CThingSearchTools() {}
CWideString::CWideString() {}
CCharString::~CCharString() {}
CWideString::~CWideString() {}
CFileInformation CDiskFileWin32::GetFileInformation() { abort(); }
CAFile * CDiskFileWin32::Clone() const { abort(); }
long CAFile::GetAlignment() const { abort(); }
bool CAFile::IsIOFinished() const { abort(); }
CWideString CDiskFileWin32::GetPathname() const { abort(); }
bool CDiskFileWin32::IsOpen() const { abort(); }
void CDiskFileWin32::SetLength(long) { abort(); }
void CDiskFileWin32::MovePosition(long) { abort(); }
void CDiskFileWin32::SetPosition(long) { abort(); }
void CDiskFileWin32::Write(void const *,long,CASuspendableProcess *) { abort(); }
void CDiskFileWin32::Read(void *,long,CASuspendableProcess *) { abort(); }
void CDiskFileWin32::Close() { abort(); }
void CDiskFileWin32::Open(CWideString const &,FileAccessType,unsigned long) { abort(); }
CFileInformation CAFile::GetFileInformation() { abort(); }
CIDrawEnvironment const * CWorld::DrawGetEnvironment() const { abort(); }
CIDrawWorldMap const * CWorld::DrawGetWorldMap() const { abort(); }
CProceduralTexture const * CWorld::DrawGetProceduralTexture() const { abort(); }
CWorldMap const & CWorld::PeekWorldMap() const { abort(); }
CWorldMap & CWorld::GetWorldMap() { abort(); }
void CWorld::PreparePrimitivesForEngine(CEnginePrimitivePrepareInfo const &) { abort(); }
void CWorld::Uninitialise() { abort(); }
void CWorld::Init() { abort(); }
C3DVector CWorld::GetGameLODCentre() const { abort(); }
void CWorld::PostInit(CDisplayEngine &) { abort(); }
CCamera CWorld::GetCurrentRenderCamera() const { abort(); }
CCamera CWorld::GetCurrentRenderCamera(CInterpolationInfo const &) const { abort(); }
CThingManager const & CWorld::PeekThingManager() const { abort(); }
CThingManager & CWorld::GetThingManager() { abort(); }
void CWorld::LoadWorldFromFile(CAFile &,long) { abort(); }
void CWorld::PostLoadInit() { abort(); }
void CThingGameObject::OnHit(CHitParameters &) { abort(); }
void CClass::Save(CCharString &) { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() { abort(); }
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &) const { abort(); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream &) { abort(); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream &) { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
bool CParentDefClassBase::IsParentDef() const { abort(); }
CDefClassBase::CSubDefInfo * CParentDefClassBase::GetPSubDefInfo(CCharString const &) { abort(); }
CDefClassBase::CSubDefInfo const * CParentDefClassBase::GetPSubDefInfo(CCharString const &) const { abort(); }
void CParentDefClassBase::RemoveSubDef(CCharString const &) { abort(); }
void CParentDefClassBase::AddSubDef(CCharString const &,long,long) { abort(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream &) { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) { abort(); }
bool CDefClassBase::IsParentDef() const { abort(); }
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) { abort(); }
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &) const { abort(); }
void CDefClassBase::RemoveSubDef(CCharString const &) { abort(); }
void CDefClassBase::AddSubDef(CCharString const &,long,long) { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
CParentDefClassBase::~CParentDefClassBase() {}
CIDrawWorld::~CIDrawWorld() {}
CBaseClass::~CBaseClass() {}
// R54-2 (agent BEH55): engine/CDiskFileWin32.h now declares GetPosition out of line (retail slot 7 = 0x0099ABD0), so this test,
// which emits the CDiskFileWin32 vtable, defines it as the header-inline body it used before (the cached Position).
long CDiskFileWin32::GetPosition() const { return Position; }
