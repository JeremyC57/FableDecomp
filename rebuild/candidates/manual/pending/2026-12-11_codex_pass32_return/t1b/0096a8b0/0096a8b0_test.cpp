// The standalone run compiles the production source in this translation unit.
// FABLE_TEST_LINK_SUBJECT removes it, so the second run requires the graded object.
#ifndef FABLE_TEST_LINK_SUBJECT
#include "0096a8b0.cpp"
#endif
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

extern "C" void* ActualTable[];
#pragma comment(linker,"/alternatename:_ActualTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" long LayerCount = 1;
extern "C" long LayerRecords[4] = {1,0,0,0};
extern "C" unsigned long Lookups = 0, Scanned = 0, Stamp = 0;
extern "C" void __fastcall RunWhisper(void*,void*,void*,void*,long,long,void*);
extern "C" void __fastcall BaseInit(void* self,void*,void* b,void* c,long p,long sp,void* name) {
    assert(self == &group && b == &brain && c == &creature && p == expectedPriority && sp == expectedScriptPriority && name == &groupName);
    assert(baseCalls++ == 0 && field<long>(self,0x28) == 999);
    field<void*>(self,4) = b;
    field<void*>(b,0x18) = c;
}
extern "C" void* __fastcall StringCreate(void* self,void*,const char* text,long length) {
    assert(length == -1 && stringCreates < 2 && field<long>(&group,0x28) == 0);
    assert(strcmp(text,stringCreates ? "OBJECT_HERO_ARENA_BLADES_TRAP_01" : "OBJECT_HERO_ARENA_SPEAR_TRAP_01") == 0);
    ++stringCreates; field<const char*>(self,0) = text; return self;
}
extern "C" void __fastcall StringDestroy(void*,void*) {
    ++stringDestroys; assert(stringDestroys == definitionReads);
}
extern "C" void* __fastcall Manager() { ++managerReads; return &definitionManager; }
extern "C" long __fastcall FindDefinition(void* self,void*,void* name) {
    assert(self == &definitionManager && field<const char*>(name,0) && definitionReads < 2);
    return definitionIDs[definitionReads++];
}
extern "C" void* __fastcall PositionOf(void* self,void*) {
    assert(self == &creature && posReads < 2 && stringDestroys == 2);
    return &positions[posReads++];
}
extern "C" void* __fastcall Peek(void* self,void*) {
    assert(self == &group && posReads == 1 + peekReads); ++peekReads; return &tools;
}
extern "C" void __fastcall AllMaps(void* self,void*,const Box* box,Vector* output) {
    assert(self == &tools && output == &field<Vector>(&tools,12) && mapReads < 2);
    assert(box->left == (long)positions[mapReads].x - 80 && box->right == (long)positions[mapReads].x + 80);
    assert(box->top == (long)positions[mapReads].y - 80 && box->bottom == (long)positions[mapReads].y + 80);
    assert(output->start == output->finish);
    output->start = mapList; output->finish = mapList + (empty ? 0 : 1); output->end = mapList + 1;
    ++mapReads;
}
extern "C" Box* __fastcall Clip(void* self,void*,Box* result,void* m,const Box* box) {
    assert(self == &tools && m == &map && box->right - box->left == 160);
    ++clipReads; result->left = result->top = 0; result->right = result->bottom = 1; return result;
}
extern "C" bool __fastcall Filter(void* self,void*,void* thing) {
    int search = mapReads - 1, i = indexOf(thing);
    assert(search >= 0 && search < 2 && i < 4 && field<long>(self,0) == definitionIDs[search]);
    ++filters[search]; return definitions[i] == definitionIDs[search];
}
extern "C" void* __fastcall CreatePointer(void* self,void*) {
    ++pointerCreates; field<void*>(self,4) = 0; return self;
}
extern "C" void __fastcall SetPointer(void* self,void*,void* item) {
    void*& old = field<void*>(self,4);
    if (old) --references[indexOf(old)];
    if (item) ++references[indexOf(item)];
    old = item;
}
extern "C" void* __fastcall ReadPointer(void* self,void*) { return field<void*>(self,4); }
extern "C" void __fastcall DestroyPointer(void* self,void*) {
    ++pointerDestroys;
    void*& item = field<void*>(self,4);
    if (item) --references[indexOf(item)];
    item = 0;
}
int main() {
    unsigned long cases = 0;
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
        for(int k=0;k<out;++k) DestroyPointer(items+k,0);
        for(int k=0;k<5;++k) assert(references[k] == 0);
        free(items); ++cases;
    }
    printf("%lu initializer, map-query and counted-vector cases\n0096a8b0_TEST PASS\n",cases);
}
#pragma comment(linker,"/alternatename:?Initialise@CAIStateGroup_EnemyCreatureBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z=@BaseInit@28")
#pragma comment(linker,"/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_LayerRecords")
#pragma comment(linker,"/alternatename:?MaxLayers@NThingMap@@3JA=_LayerCount")
#pragma comment(linker,"/alternatename:?SearchID@CThingSearchTools@@2KA=_Stamp")
#pragma comment(linker,"/alternatename:?NoLookups@CThingSearchTools@@2KA=_Lookups")
#pragma comment(linker,"/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_Scanned")
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@CreatePointer@8")
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DestroyPointer@8")
#pragma comment(linker,"/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ReadPointer@8")
#pragma comment(linker,"/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPointer@12")
#pragma comment(linker,"/alternatename:??RCThingFilter_HasDefGlobalIndex@@QBE_NABVCThing@@@Z=@Filter@12")
#pragma comment(linker,"/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@Clip@20")
#pragma comment(linker,"/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@AllMaps@16")
#pragma comment(linker,"/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Peek@8")
#pragma comment(linker,"/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@8")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@StringDestroy@8")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringCreate@16")
#pragma comment(linker,"/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@FindDefinition@12")
#pragma comment(linker,"/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Manager@0")
#pragma comment(linker,"/alternatename:@RunWhisper@28=?Initialise@CAIStateGroup_WhisperPotionCombat@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z")
