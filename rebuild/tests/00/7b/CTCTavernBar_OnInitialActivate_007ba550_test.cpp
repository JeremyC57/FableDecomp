#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThingObject.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

namespace std {
template void vector<CIntelligentPointer<CThingObject> >::_M_insert_overflow(
    iterator, const value_type&, const __false_type&, size_type, bool);
}
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@IPInit@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringInit@16")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@IPDrop@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDrop@8")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddComponent@20")
#pragma comment(linker, "/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=@CreateJug@24")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@LookupDef@12")
#pragma comment(linker, "/alternatename:?GetFreeNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@VCCharString@@AAJJ_N@Z=@FreePoint@36")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@IPGet@8")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@8")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@Players@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@IPSet@12")
#pragma comment(linker, "/alternatename:?SetPOwner@CTCOwnedEntity@@QAEXPAVCThing@@@Z=@SetOwner@12")
#pragma comment(linker, "/alternatename:@Activate@8=?OnInitialActivate@CTCTavernBar@@UAEXXZ")

// Physical ABI input records for a native integration test. Every component
// lookup and all production vector, copy, position and ownership operations
// run in the separately compiled OnInitialActivate object.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct Str { const char* p; };
struct V3 { float x,y,z; };
struct Axes { V3 a,b; };
struct Ptr { void* v; void* item; };
struct Entry { int type; void* object; };
struct RawObject { unsigned long data[64]; };
static RawObject owner, objects[3], created[3], components[3], owned[3], physics[3], worldState, defmgr, players, player;
static unsigned long bar[8], pointState;
static Entry ownerEntries[1], jugEntries[3][3];
static void* physicsVtbl[76];
static int failures, requested, nextPoint, made, slotCalls, added, assigned, strings, livePointers;
static void ck(bool ok,int line) { if(!ok) { printf("failure line %d\n",line); ++failures; } }
#define CHECK(x) ck((x),__LINE__)
extern "C" void __fastcall Activate(void*,void*);
extern "C" void* __fastcall StringInit(Str* self,void*,const char* text,long len) { CHECK(len==-1);self->p=text;++strings;return self; }
extern "C" void __fastcall StringDrop(Str* self,void*) { --strings;self->p=0; }
extern "C" void* __fastcall IPInit(Ptr* self,void*) {self->item=0;++livePointers;return self;}
extern "C" void __fastcall IPDrop(Ptr* self,void*) {self->item=0;--livePointers;}
extern "C" void* __fastcall IPGet(const Ptr* self,void*) {return self->item;}
extern "C" void __fastcall IPSet(Ptr* self,void*,void* item) {self->item=item;}
extern "C" void* __fastcall World(void* self,void*) {CHECK(self==bar);return &worldState;}
extern "C" long __fastcall LookupDef(void* self,void*,const Str* s) {CHECK(self==&defmgr && strcmp(s->p,"OBJECT_VILLAGE_TAVERN_JUG")==0);return 833;}
extern "C" void* __fastcall Players(void* self,void*) {CHECK(self==bar);return &players;}
extern "C" void* __fastcall MainPlayer(void* self,void*) {CHECK(self==&players);return &player;}
static V3 position(int k) { V3 v={(float)(k+3),(float)(k*4-1),(float)(30+k)};return v; }
static Axes orientation(int k) { Axes h={position(k+8),position(k+10)};return h; }
extern "C" bool __fastcall FreePoint(void* self,void*,void* who,V3* pos,Axes* axes,Str name,long* index,long flags,bool reserve)
{
    CHECK(self==&pointState && who==&owner && flags==0 && reserve && strcmp(name.p,"ACTION_POINT_JUGEMPTY")==0);
    --strings; // the by-value CCharString parameter is destroyed by this called member
    if(nextPoint>=requested) return false;
    *pos=position(nextPoint);*axes=orientation(nextPoint);*index=80+nextPoint;++nextPoint;return true;
}
extern "C" void* __fastcall CreateJug(long def,const V3* pos,long playerNum,const Axes* axes,unsigned long flags,const Str* name)
{
    const V3 wanted=position(made);
    CHECK(def==833 && playerNum==17 && axes==0 && flags==0 && name->p[0]==0 && memcmp(&wanted,pos,sizeof(wanted))==0);
    return &objects[made++];
}
extern "C" void __fastcall SetOrientation(void* self, void*, const Axes* h)
{
    Axes wanted=orientation(slotCalls);CHECK(self==&physics[slotCalls] && memcmp(h,&wanted,sizeof(wanted))==0);++slotCalls;
}
extern "C" void* __fastcall AddComponent(void* self,void*,const Str* name,bool force,const void* params)
{
    CHECK(self==&objects[added/2] && !force && !params && strcmp(name->p,(added%2)?"CTCOwnedEntity":"CTCCreatedEntity")==0);
    ++added;return 0;
}
extern "C" void __fastcall SetOwner(void* self,void*,void* thing) { CHECK(self==&owned[assigned++] && thing==&owner); }
static void pointMap(RawObject& obj,Entry* table,int count)
{
    obj.data[0x44/4]=(unsigned long)table;obj.data[0x48/4]=(unsigned long)(table+count);
    for(int i=0;i<count;++i) obj.data[0x20/4+(table[i].type/32)]|=1UL<<(table[i].type%32);
}
static void run(int n)
{
    memset(bar,0,sizeof(bar));memset(&owner,0,sizeof(owner));memset(objects,0,sizeof(objects));memset(created,0,sizeof(created));
    requested=n;nextPoint=made=slotCalls=added=assigned=strings=livePointers=0;
    worldState.data[4]=(unsigned long)&defmgr;player.data[0x28/4]=17;
    bar[1]=(unsigned long)&owner;ownerEntries[0].type=46;ownerEntries[0].object=&pointState;pointMap(owner,ownerEntries,1);
    for(int i=0;i<3;++i) {
        jugEntries[i][0].type=50;jugEntries[i][0].object=created+i;
        jugEntries[i][1].type=51;jugEntries[i][1].object=owned+i;
        jugEntries[i][2].type=187;jugEntries[i][2].object=components+i;
        pointMap(objects[i],jugEntries[i],3);objects[i].data[0x60/4]=(unsigned long)(physics+i);
        physics[i].data[0]=(unsigned long)physicsVtbl;physicsVtbl[75]=(void*)SetOrientation;
    }
    Activate(bar,0);
    CHECK(nextPoint==n && made==n && slotCalls==n && added==n*2 && assigned==n && strings==0 && livePointers==n);
    Ptr* jugs=(Ptr*)bar[3];CHECK(n==0 ? bar[3]==bar[4] : ((Ptr*)bar[4]-jugs)==n);
    for(int i=0;i<n;++i) {
        Axes h=orientation(i);V3 v=position(i);CHECK(jugs[i].item==&objects[i]);
        CHECK(memcmp((char*)&components[i]+0x11,&h,sizeof(h))==0);
        CHECK(memcmp((char*)&components[i]+0x29,&v,sizeof(v))==0);
        CHECK((((unsigned char*)&objects[i])[0x91]&2)!=0);
        CHECK(((Ptr*)((char*)&created[i]+0xc))->item==&owner);
    }
    free(jugs);
}
int main()
{
    run(0);run(1);run(3);
    if(failures) return 1;
    puts("007ba550_TEST PASS empty and three physical jug paths, typed growth, orientation, slots and ownership");
    return 0;
}
