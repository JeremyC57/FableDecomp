// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "0096a8b0.cpp". Codex bound the row's 19 external references to C-named fastcall recorders
// with linker aliases (no linker pragma in a test). The port includes the row's shared headers and defines each referenced member
// directly with the body of Codex's recorder for it (the recorders' checks and counters unchanged):
//   CAIStateGroup_EnemyCreatureBase::Initialise (BaseInit), NThingMap::LayerInfo / MaxLayers and the three CThingSearchTools
//   counters (data), the CBaseIntelligentPointer constructor, destructor, GetPItem and SetPItem, CThingFilter_HasDefGlobalIndex's
//   operator(), CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea and GetAllThingMapsInArea, CAIStateGroupBase::
//   PeekThingSearchTools, CThing::GetPos, the CCharString (const char*, long) constructor and destructor, CDefinitionManager::
//   GetDefGlobalIndexFromName and CGameDefinitionManager::Get. The CIntelligentPointer<CThing> vtable Codex aliased is read from a
//   constructed pointer, and the row is called by its qualified name. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ORIGINAL_SETPTR_PASS22
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_WhisperPotionCombat.h"
#include "engine/CAIBrain.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef assert
#define assert(expression) ((expression) ? (void)0 : (fprintf(stderr,"failed line %d: %s\n",__LINE__,#expression),fflush(stderr),abort()))

namespace {
struct Block { unsigned char bytes[160]; };
struct Box { long left, top, right, bottom; };
struct Position { float x, y, z; };
struct Handle { void* table; void* item; };
struct Node { void* who; Node* next; Node* prev; void* cell; };
struct Vector { void* start; void* finish; void* end; };

Block group, brain, creature, map, tools, who[4], things[5];
int definitionManager, groupName, definitions[4], references[5];
void* mapList[] = { &map };
Node nodes[8]; Node* cell;
long levelInfo[5];
Vector cells;
Position positions[2];
long expectedPriority, expectedScriptPriority, definitionIDs[2];
int stringCreates, stringDestroys, managerReads, definitionReads, posReads, baseCalls, mapReads, clipReads, peekReads, filters[2], empty;
unsigned int pointerCreates, pointerDestroys;
template<class T> T& field(void* object, int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(object) + offset);
}
int indexOf(const void* p) {
    for (int i = 0; i < 5; ++i) if (p == &things[i]) return i;
    assert(false); return -1;
}
}

static void* ActualTable;
long NThingMap::MaxLayers = 1;
const NThingMap::CLayerInfo NThingMap::LayerInfo[1] = {{1,0}};
unsigned long CThingSearchTools::NoLookups = 0, CThingSearchTools::NoThingsScanned = 0, CThingSearchTools::SearchID = 0;
#define Lookups CThingSearchTools::NoLookups
#define Stamp CThingSearchTools::SearchID
static void RunWhisper(void* self,void*,void* b,void* c,long p,long sp,void* name) {
    static_cast<CAIStateGroup_WhisperPotionCombat*>(self)->CAIStateGroup_WhisperPotionCombat::Initialise(*static_cast<CAIBrain*>(b),
        *static_cast<CThingAICreature*>(c),p,(EScriptAIPriority)sp,*static_cast<const CCharString*>(name));
}
void CAIStateGroup_EnemyCreatureBase::Initialise(CAIBrain& brain_ref,CThingAICreature& creature_ref,long p,EScriptAIPriority sp_value,const CCharString& name_ref) {
    void* self=this; void* b=&brain_ref; void* c=&creature_ref; long sp=(long)sp_value; const void* name=&name_ref;
    assert(self == &group && b == &brain && c == &creature && p == expectedPriority && sp == expectedScriptPriority && name == &groupName);
    assert(baseCalls++ == 0 && field<long>(self,0x28) == 999);
    field<void*>(self,4) = b;
    field<void*>(b,0x18) = c;
}
CCharString::CCharString(const char* text,long length) {
    void* self=this;
    assert(length == -1 && stringCreates < 2 && field<long>(&group,0x28) == 0);
    assert(strcmp(text,stringCreates ? "OBJECT_HERO_ARENA_BLADES_TRAP_01" : "OBJECT_HERO_ARENA_SPEAR_TRAP_01") == 0);
    ++stringCreates; field<const char*>(self,0) = text;
}
CCharString::~CCharString() {
    ++stringDestroys; assert(stringDestroys == definitionReads);
}
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { ++managerReads; return *reinterpret_cast<CGameDefinitionManager*>(&definitionManager); }
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name_ref) const {
    const void* self=this; void* name=const_cast<CCharString*>(&name_ref);
    assert(self == &definitionManager && field<const char*>(name,0) && definitionReads < 2);
    return definitionIDs[definitionReads++];
}
const C3DVector& CThing::GetPos() const {
    const void* self=this;
    assert(self == &creature && posReads < 2 && stringDestroys == 2);
    return *reinterpret_cast<const C3DVector*>(&positions[posReads++]);
}
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const {
    const void* self=this;
    assert(self == &group && posReads == 1 + peekReads); ++peekReads; return *reinterpret_cast<const CThingSearchTools*>(&tools);
}
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box_ref,std::vector<NThingMap::CThingMap*>& output_ref) const {
    const void* self=this; const Box* box=reinterpret_cast<const Box*>(&box_ref); Vector* output=reinterpret_cast<Vector*>(&output_ref);
    assert(self == &tools && output == &field<Vector>(&tools,12) && mapReads < 2);
    assert(box->left == (long)positions[mapReads].x - 80 && box->right == (long)positions[mapReads].x + 80);
    assert(box->top == (long)positions[mapReads].y - 80 && box->bottom == (long)positions[mapReads].y + 80);
    assert(output->start == output->finish);
    output->start = mapList; output->finish = mapList + (empty ? 0 : 1); output->end = mapList + 1;
    ++mapReads;
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& m_ref,const C2DBoxI& box_ref) const {
    const void* self=this; const void* m=&m_ref; const Box* box=reinterpret_cast<const Box*>(&box_ref);
    assert(self == &tools && m == &map && box->right - box->left == 160);
    C2DBoxI clipped; Box* result=reinterpret_cast<Box*>(&clipped);
    ++clipReads; result->left = result->top = 0; result->right = result->bottom = 1; return clipped;
}
bool CThingFilter_HasDefGlobalIndex::operator()(const CThing& thing_ref) const {
    void* self=const_cast<CThingFilter_HasDefGlobalIndex*>(this); const void* thing=&thing_ref;
    int search = mapReads - 1, i = indexOf(thing);
    assert(search >= 0 && search < 2 && i < 4 && field<long>(self,0) == definitionIDs[search]);
    ++filters[search]; return definitions[i] == definitionIDs[search];
}
CBaseIntelligentPointer::CBaseIntelligentPointer() {
    void* self=this;
    ++pointerCreates; field<void*>(self,4) = 0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    void* self=this;
    void*& old = field<void*>(self,4);
    if (old) --references[indexOf(old)];
    if (item) ++references[indexOf(item)];
    old = item;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return field<CBaseObject*>(const_cast<CBaseIntelligentPointer*>(this),4); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    void* self=this;
    ++pointerDestroys;
    void*& item = field<void*>(self,4);
    if (item) --references[indexOf(item)];
    item = 0;
}
static void TestDestroy(void* item) {   // Codex called its DestroyPointer recorder on each vector slot
    ++pointerDestroys;
    void*& thing = field<void*>(item,4);
    if (thing) --references[indexOf(thing)];
    thing = 0;
}
int main() {
    unsigned long cases = 0;
    {   // the CIntelligentPointer<CThing> vtable, from a constructed pointer
        CIntelligentPointer<CThing> probe;
        ActualTable = *reinterpret_cast<void**>(&probe);
    }
    for (int selected = 0; selected < 16; ++selected)
    for (int dead = 0; dead < 16; ++dead)
    for (int existing = 0; existing < 2; ++existing)
    for (int duplicates = 0; duplicates < 2; ++duplicates)
    for (int sharedIndex = 0; sharedIndex < 2; ++sharedIndex)
    for (empty = 0; empty < 2; ++empty) {
        memset(&group,0,sizeof(group)); memset(&tools,0,sizeof(tools));
        memset(who,0,sizeof(who)); memset(things,0,sizeof(things)); memset(references,0,sizeof(references));
        stringCreates = stringDestroys = managerReads = definitionReads = posReads = baseCalls = mapReads = clipReads = peekReads = filters[0] = filters[1] = 0;
        pointerCreates = pointerDestroys = 0;
        positions[0].x = -11.75f; positions[0].y = 3.9f; positions[1].x = 7.2f; positions[1].y = -4.1f;
        expectedPriority = selected - dead; expectedScriptPriority = dead & 3;
        definitionIDs[0] = 173; definitionIDs[1] = sharedIndex ? 173 : 224;
        for (int i = 0; i < 4; ++i) {
            definitions[i] = selected & (1<<i) ? 173 : 224;
            things[i].bytes[0x91] = dead & (1<<i) ? 1 : 2;
            field<void*>(&who[i],4) = &things[i];
        }
        int count = duplicates ? 8 : 4;
        for (int n = 0; n < count; ++n) {
            nodes[n].who = &who[n%4]; nodes[n].next = n+1 < count ? nodes+n+1 : 0;
        }
        cell = nodes; cells.start = &cell;
        field<Vector*>(&map,0x14) = &cells; field<long*>(&map,4) = levelInfo; levelInfo[1] = 1;
        field<long>(&group,0x28) = 999;
        Vector& traps = field<Vector>(&group,0x1c);
        if (existing) {
            Handle* before = (Handle*)malloc(sizeof(Handle)); before->item = &things[4];
            before->table = ActualTable; traps.start = before; traps.finish = traps.end = before+1; references[4] = 1;
        }
        unsigned long previousLookups=Lookups, previousStamp=Stamp;
        RunWhisper(&group,0,&brain,&creature,expectedPriority,expectedScriptPriority,&groupName);
        assert(baseCalls == 1 && stringCreates == 2 && stringDestroys == 2 && managerReads == 2 && definitionReads == 2);
        assert(posReads == 2 && mapReads == 2 && peekReads == 2 && clipReads == (empty ? 0 : 2));
        assert(filters[0] == (empty ? 0 : 4) && filters[1] == (empty ? 0 : 4));
        assert(Lookups == previousLookups+2 && Stamp == previousStamp+2 && field<long>(&group,0x28) == 0);
        Handle* items=(Handle*)traps.start; int out=0, expectedRefs[5]={0,0,0,0,0};
        if (existing) { assert(items[out++].item == &things[4]); ++expectedRefs[4]; }
        if (!empty) for (int query=0;query<2;++query) for (int k=0;k<4;++k)
            if (definitions[k]==definitionIDs[query] && !(dead & (1<<k))) {
                assert(items && items[out++].item==&things[k]); ++expectedRefs[k];
            }
        assert((items ? items+out : 0) == traps.finish);
        for(int k=0;k<5;++k) assert(expectedRefs[k] == references[k]);
        assert(pointerCreates + existing == pointerDestroys + out);
        for(int k=0;k<out;++k) TestDestroy(items+k);
        for(int k=0;k<5;++k) assert(references[k] == 0);
        free(items); ++cases;
    }
    printf("%lu initializer, map-query and counted-vector cases\n0096a8b0_TEST PASS\n",cases);
}