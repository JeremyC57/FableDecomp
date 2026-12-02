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
union Storage { double alignment; unsigned char bytes[0x700]; };
Storage objects[ObjectCount], components[ObjectCount], keys[ObjectCount];
Storage graphic, world, worldMap, script, mode;
void* actorTable[44], *worldTable[9], *scriptTable[396], *modeTable[2];
C3DVector position, lodCentre;
float water, ground;
bool movie, rendered, standing, hover;
unsigned cases;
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

struct VirtualCalls {
    bool inMovie() const { CHECK(this == (const void*)script.bytes); return movie; }
    C3DVector centre() const { CHECK(this == (const void*)world.bytes); return lodCentre; }
    const CThing* thingStandingOn() const { CHECK(this == (const void*)object(Actor)); return standing ? object(Marker) : 0; }
    NCreatureMode::EMode type() const { CHECK(this == (const void*)mode.bytes); return hover ? NCreatureMode::MODE_HOVER : (NCreatureMode::EMode)0; }
};
template<class Method> void bind(void** slot, Method method) { CHECK(sizeof(method) == sizeof(void*)); memcpy(slot, &method, sizeof(void*)); }

}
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

namespace { bool observedRipple, observedWade; float observedHeight; }
// Test trampoline for the private production query. This TU sees only its declaration.
void CTCWaterWader::FrameUpdate() {
    IsInWater(observedRipple, observedWade, observedHeight);
}

int main() {
    bind(actorTable+39, &VirtualCalls::thingStandingOn); bind(worldTable+8, &VirtualCalls::centre);
    bind(scriptTable+395, &VirtualCalls::inMovie); bind(modeTable+1, &VirtualCalls::type);
    savePointer(objects[Actor].bytes,0,actorTable); savePointer(objects[Actor].bytes,0x64,graphic.bytes);
    savePointer(world.bytes,0,worldTable); savePointer(world.bytes,0x38,script.bytes);
    savePointer(script.bytes,0,scriptTable); savePointer(mode.bytes,0,modeTable);
    static const float heights[] = { -1.0f, 0.0f, 0.05f, 0.0625f, 0.125f, 0.5f, 1.0f, 8.0f };
    static const float terrain[] = { -1.0f, 0.0f, 0.1f, 0.25f, 1.0f };
    static const float feet[] = { -1.0f, 0.0f, 0.25f, 0.875f, 1.0f };
    CTCWaterWader wader(*object(Actor));
    for (unsigned mask=0;mask<64;++mask) {
        movie=(mask&1)!=0; rendered=(mask&2)!=0; standing=(mask&4)!=0;
        hover=(mask&8)!=0; bool hasMode=(mask&16)!=0, distant=(mask&32)!=0;
        setComponent(Actor,CTCCreatureModeManager::StatGetInterfaceType(),hasMode);
        for(unsigned h=0;h<8;++h)for(unsigned g=0;g<5;++g)for(unsigned f=0;f<5;++f) {
            water=heights[h]; ground=terrain[g]; position=C3DVector(-3,5,feet[f]);
            lodCentre=position; lodCentre.X+=distant?20.25f:20.0f;
            observedRipple=observedWade=true; observedHeight=317.0f;
            wader.FrameUpdate();
            bool checks=(movie||(!distant&&rendered))&&!standing&&hasMode&&!hover;
            bool wet=checks&&water>g_OnGroundTolerance;
            CHECK(observedHeight==(checks?water:0.0f));
            CHECK(observedRipple==(wet&&water-ground>0.1f)); CHECK(observedWade==(wet&&water-position.Z>0.7f));
            ++cases;
        }
    }
    CHECK(cases==12800); puts("007b5ca0_TEST PASS"); return 0;
}
