// FrameUpdate is supplied by the separate production object.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PASS22_WATERHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEADPOS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_PASS22_STATICFOCAL
#define FABLE_RETAIL_DRAIN_PULSE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DCOORDI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_NOINLINE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST

#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCWaterWader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
void check(bool condition, int line) {
    if (!condition) { printf("WaterWader check at line %d\n", line); exit(1); }
}
#define CHECK(x) check((x),__LINE__)

enum Object { Actor, Ripple, Waterfall, Marker, ObjectCount };
enum Action { SplashCreate = 1, RippleCreate, RippleAttach, RippleEnd, FallCreate, FallAttach, FallKill };
union Storage { double alignment; unsigned char bytes[0x700]; };
Storage objects[ObjectCount], components[ObjectCount], keys[ObjectCount];
Storage graphic, world, worldMap, script, mode, search, gameDefinitions;
Storage map, layer, cells, cell, node, mapwho;
void* actorTable[44], *worldTable[9], *scriptTable[396], *modeTable[2];
NThingMap::CThingMap* maps[1];
C3DVector position, focal, head, lodCentre, markerPosition;
float water, ground;
bool movie, rendered, standing, hover, markerPresent, matchingDefinition, returnRipple, returnWaterfall;
unsigned actions[8], actionCount, cases, queries;
C2DBoxI scanned;
CThing* object(Object n) { return reinterpret_cast<CThing*>(objects[n].bytes); }
void savePointer(unsigned char* data, unsigned offset, const void* value) { memcpy(data + offset, &value, sizeof(value)); }
void saveLong(unsigned char* data, unsigned offset, long value) { memcpy(data + offset, &value, sizeof(value)); }
void vectorRange(unsigned char* data, const void* start, const void* finish, const void* cap) {
    savePointer(data, 0, start); savePointer(data, 4, finish); savePointer(data, 8, cap);
}
void setComponent(Object which, ETCInterfaceType type, bool present) {
    unsigned index = static_cast<unsigned>(type);
    saveLong(objects[which].bytes, 0x20 + (index / 32) * 4, present ? 1ul << (index % 32) : 0);
    saveLong(keys[which].bytes, 0, type);
    savePointer(keys[which].bytes, 4, components[which].bytes);
    vectorRange(objects[which].bytes + 0x44, keys[which].bytes, keys[which].bytes + (present ? 8 : 0), keys[which].bytes + 8);
}
bool equalVector(const C3DVector& lhs, const C3DVector& rhs) { return lhs.X == rhs.X && lhs.Y == rhs.Y && lhs.Z == rhs.Z; }
void action(Action value) { CHECK(actionCount < 8); actions[actionCount++] = value; }
struct VirtualCalls {
    bool inMovie() const { CHECK(this == (const void*)script.bytes); return movie; }
    C3DVector centre() const { CHECK(this == (const void*)world.bytes); return lodCentre; }
    const CThing* thingStandingOn() const { CHECK(this == (const void*)object(Actor)); return standing ? object(Marker) : 0; }
    NCreatureMode::EMode type() const { CHECK(this == (const void*)mode.bytes); return hover ? NCreatureMode::MODE_HOVER : (NCreatureMode::EMode)0; }
};
template<class Method> void bind(void** slot, Method method) { CHECK(sizeof(method) == sizeof(void*)); memcpy(slot, &method, sizeof(void*)); }

struct TextEntry { const CCharString* string; const char* text; };
TextEntry texts[12];
const char* textOf(const CCharString& string) {
    for (unsigned i = 0; i < 12; ++i) if (texts[i].string == &string) return texts[i].text;
    CHECK(false); return "";
}
}
CCharString::CCharString(const char* text, long length) : PStringData(0) {
    CHECK(text && length == -1);
    for (unsigned i = 0; i < 12; ++i) if (!texts[i].string) { texts[i].string = this; texts[i].text = text; return; }
    CHECK(false);
}
CCharString::~CCharString() {
    for (unsigned i = 0; i < 12; ++i) if (texts[i].string == this) { texts[i].string = 0; return; }
    CHECK(false);
}
const CCharString MAIN_FOCAL_POSITION_NAME("MAIN_FOCAL_POSITION");
const float g_OnGroundTolerance = 0.05f;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData = reinterpret_cast<CBaseObjectPointer*>(p); }
const C3DVector& CThing::GetPos() const { CHECK(this == object(Actor)); return position; }
CWorld& CTCBase::GetWorld() const { return *reinterpret_cast<CWorld*>(world.bytes); }
const CWorldMap& CTCBase::PeekWorldMap() const { return *reinterpret_cast<CWorldMap*>(worldMap.bytes); }
float CWorldMap::GetWaterSizeZAt(const C3DVector& p) const { CHECK(equalVector(p,position)); return water; }
float CWorldMap::GetGroundSizeZAt(const C3DVector& p) const { CHECK(equalVector(p,position)); return ground; }
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const {
    CHECK(this == (const void*)components[Actor].bytes); return *reinterpret_cast<CModeBase*>(mode.bytes);
}
bool NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const { CHECK(this == (const void*)graphic.bytes); return rendered; }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetStaticFocalPos() const { CHECK(this == (const void*)graphic.bytes); return focal; }
C3DVector CThingCreatureBase::GetHeadPos(bool animated) const { CHECK(this == (const void*)object(Actor) && !animated); return head; }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { return *reinterpret_cast<CGameDefinitionManager*>(gameDefinitions.bytes); }
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const {
    CHECK(!strcmp(textOf(name),"MARKER_WATERFALL_SPOT")); return 0x37ae;
}
bool CThingFilter_HasDefGlobalIndex::operator()(const CThing& t) const {
    CHECK(&t == object(Marker) && DefGlobalIndex == 0x37ae); return matchingDefinition;
}
bool CThingFilter_In2DRange::operator()(const CThing& t) const {
    CHECK(&t == object(Marker) && equalVector(Pos,position) && Range == 1.5f);
    float x = markerPosition.X - Pos.X, y = markerPosition.Y - Pos.Y;
    return x*x + y*y < Range*Range;
}
unsigned long CThingSearchTools::NoThingsScanned, CThingSearchTools::NoLookups, CThingSearchTools::SearchID;
namespace NThingMap { long MaxLayers = 1; const CLayerInfo LayerInfo[1] = {}; }
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box, std::vector<NThingMap::CThingMap*>& out) const {
    CHECK(this == (const void*)search.bytes); scanned = box; ++queries;
    vectorRange(reinterpret_cast<unsigned char*>(&out), maps, maps + (markerPresent ? 1 : 0), maps + 1);
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& which, const C2DBoxI&) const {
    CHECK(&which == maps[0]); C2DBoxI area; area.TLX = area.TLY = 0; area.BRX = area.BRY = 1; return area;
}
CThing* __fastcall CTCDParticleEmitter::Create(const CCharString& name, const C3DVector& where, bool oneShot) {
    const char* text = textOf(name);
    if (!strcmp(text, "SMALL_SPLASH")) { CHECK(oneShot && where.X==position.X && where.Y==position.Y && where.Z==water); action(SplashCreate); return 0; }
    if (!strcmp(text, "WADE_TEST")) { CHECK(!oneShot && equalVector(where,focal)); action(RippleCreate); return returnRipple ? object(Ripple) : 0; }
    CHECK(!strcmp(text, "WATERFALLSPLASH") && !oneShot && equalVector(where,head)); action(FallCreate); return returnWaterfall ? object(Waterfall) : 0;
}
void CTCDParticleEmitter::AttachToThing(CThing& parent, long flags, const CCharString& helper, long index, float offset) {
    CHECK(&parent==object(Actor) && !index && offset==0.0f);
    if (this==(const void*)components[Ripple].bytes) {
        CHECK(flags==(AF_MOVING|AF_FLOAT_ON_WATER) && !strcmp(textOf(helper),"")); action(RippleAttach);
    } else {
        CHECK(this==(const void*)components[Waterfall].bytes && flags==(AF_MOVING|AF_ATTACH_HELPER) && &helper==&MAIN_FOCAL_POSITION_NAME); action(FallAttach);
    }
}
void CTCDParticleEmitter::EnterTimelineEnd() { CHECK(this==(const void*)components[Ripple].bytes); action(RippleEnd); }
void CThing::Kill(bool immediate) { CHECK(this==object(Waterfall) && immediate); action(FallKill); }
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase &) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &) { abort(); }
void CTCBase::Copy(const CTCBase &) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString &) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase &) { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent), ToBeRemoved(false), IsInGlobalUpdateTCs(false) {}
CTCBase::~CTCBase() {}
CTCWaterWader::CTCWaterWader(CThing& parent) : CTCBase(parent), OldWade(false) {}
CTCWaterWader::~CTCWaterWader() {}
bool CTCWaterWader::HasFrameUpdate() const { return true; }
ETCInterfaceType CTCWaterWader::GetInterfaceType() const { return TCI_WATER_WADER; }
CCharString CTCWaterWader::GetClassTypeName() const { abort(); }

int main() {
    bind(actorTable+39, &VirtualCalls::thingStandingOn); bind(worldTable+8, &VirtualCalls::centre);
    bind(scriptTable+395, &VirtualCalls::inMovie); bind(modeTable+1, &VirtualCalls::type);
    savePointer(objects[Actor].bytes,0,actorTable); savePointer(objects[Actor].bytes,0x64,graphic.bytes);
    savePointer(world.bytes,0,worldTable); savePointer(world.bytes,0x38,script.bytes); savePointer(world.bytes,0x20,search.bytes);
    savePointer(script.bytes,0,scriptTable); savePointer(mode.bytes,0,modeTable);
    maps[0]=reinterpret_cast<NThingMap::CThingMap*>(map.bytes);
    vectorRange(map.bytes+4,layer.bytes,layer.bytes+20,layer.bytes+20); saveLong(layer.bytes,4,1);
    vectorRange(map.bytes+20,cells.bytes,cells.bytes+12,cells.bytes+12);
    vectorRange(cells.bytes,cell.bytes,cell.bytes+4,cell.bytes+4); savePointer(cell.bytes,0,node.bytes);
    savePointer(node.bytes,0,mapwho.bytes); savePointer(mapwho.bytes,4,object(Marker));
    saveLong(objects[Marker].bytes,0x6c,15);
    setComponent(Ripple,TCI_PARTICLE_EMITTER,true); setComponent(Waterfall,TCI_PARTICLE_EMITTER,true);
    focal=C3DVector(7,8,9); head=C3DVector(-2,6,11);
    static const float depths[][3] = {
        {0.0f,-2,-3}, {0.05f,-2,-3}, {0.15f,0.1f,0.05f},
        {1.0f,0.60f,0.40f}, {1.0f,0.60f,0.0f}, {1.0f,0.95f,0.0f}
    };
    for (unsigned visibility=0; visibility<16; ++visibility) {
        for (unsigned condition=0; condition<8; ++condition) {
            for (unsigned particle=0; particle<4; ++particle) {
                CTCWaterWader wader(*object(Actor));
                bool lastWade=false, rippleActive=false, waterfallActive=false;
                for (unsigned frame=0; frame<12; ++frame) {
                    unsigned depth=frame%6;
                    water=depths[depth][0]; ground=depths[depth][1]; position=C3DVector(-3.0f,5.0f,depths[depth][2]);
                    movie=(visibility&1)!=0; rendered=(visibility&2)!=0; standing=(visibility&4)!=0; hover=(condition&1)!=0;
                    bool hasMode=(visibility&8)!=0; setComponent(Actor,CTCCreatureModeManager::StatGetInterfaceType(),hasMode);
                    lodCentre=position; bool distant=(condition&2)!=0; if (distant) lodCentre.X+=21.0f;
                    markerPosition=position; bool inRange=(condition&4)==0; if (!inRange) markerPosition.Y+=2.0f;
                    markerPresent=frame!=7 && frame!=9; matchingDefinition=frame!=4;
                    returnRipple=(particle&1)!=0; returnWaterfall=(particle&2)!=0;
                    bool reachesWater=(movie||(!distant&&rendered))&&!standing&&hasMode&&!hover;
                    bool searches=reachesWater && water>g_OnGroundTolerance;
                    bool wades=searches && water-position.Z>0.7f;
                    bool ripples=searches && water-ground>0.1f;
                    bool falls=searches && markerPresent && matchingDefinition && inRange;
                    unsigned expected[8], n=0;
                    if (wades && !lastWade) expected[n++]=SplashCreate;
                    if (!rippleActive && ripples) { expected[n++]=RippleCreate; if (returnRipple) expected[n++]=RippleAttach; rippleActive=returnRipple; }
                    else if (rippleActive && !ripples) { expected[n++]=RippleEnd; rippleActive=false; }
                    if (!waterfallActive && falls) { expected[n++]=FallCreate; if (returnWaterfall) expected[n++]=FallAttach; waterfallActive=returnWaterfall; }
                    else if (waterfallActive && !falls) { expected[n++]=FallKill; waterfallActive=false; }
                    lastWade=wades; queries=0; actionCount=0;
                    wader.FrameUpdate();
                    CHECK(queries==(searches?1u:0u)); CHECK(actionCount==n && !memcmp(actions,expected,n*sizeof(unsigned)));
                    if (searches) CHECK(scanned.TLX==-5 && scanned.BRX==-1 && scanned.TLY==3 && scanned.BRY==7);
                    ++cases;
                }
            }
        }
    }
    CHECK(cases==6144); puts("007b5e50_TEST PASS"); return 0;
}
