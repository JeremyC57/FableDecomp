#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CREATURE_HIT_DRAW
#define FABLE_RETAIL_C3DVECTOR
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureHitNotification.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"


#include <stdio.h>
#include <string.h>
#include <stddef.h>

union AlignedBytes { void* word; double wide; unsigned char bytes[1024]; };
static AlignedBytes scene, definitions, definition, simulatedWorld, parent, component, engine, info;
static long fixtureFrame;
static long* frameLocation=&fixtureFrame;
static long* fpsLocation;
static long bindCounter(long* target, long** location) { *location = target; return 0; }
long CMainGameComponent::ConstantFPS = bindCounter(&ConstantFPS, &fpsLocation);
CThingManager* CThing::PCurrentThingManager = reinterpret_cast<CThingManager*>(scene.bytes);
static unsigned total, seen;
static bool watching; static unsigned freed;
extern "C" void __cdecl free(void*) { if (watching) ++freed; }    // counted only: every node of a trail and its ring are given back
static char sink;
static void Scrub() { char old[512]; memset(old, 0xcc, sizeof(old)); sink = old[7]; }    // no old return address below the call
static bool accepted;
static long graphicIndex;
static float expectedTime;
static unsigned int geometry[7];
static const void* expectedReceiver;
static void putPointer(unsigned char* p, void* target) { memcpy(p, &target, sizeof(target)); }

#ifndef FABLE_TEST_REAL_HIT_GROUP
#include "../src/compiled/00/77/CEnginePrimitiveWeaponTrail_CEnginePrimitiveWeaponTrail_007703b0.cpp"
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const {
    return *reinterpret_cast<const CGameDefinitionManager*>(definitions.bytes);
}
const CWorld& CTCBase::PeekWorld() const {
    return *reinterpret_cast<const CWorld*>(simulatedWorld.bytes);
}
long FABLE_FASTCALL CWorld::GetFrame() { return *frameLocation; }
#endif

#ifdef _MSC_VER
static void __fastcall Render(void* receiver, void*, const CEnginePrimitive& base)
#else
static void Render(void* receiver, const CEnginePrimitive& base)
#endif
{
    const CEnginePrimitiveWeaponTrail& trail = static_cast<const CEnginePrimitiveWeaponTrail&>(base);
    const unsigned int which = seen++;
    if (receiver!=expectedReceiver || which>=total || trail.Type!=ENGINE_PRIMITIVE_WEAPON_TRAIL ||
        trail.GraphicIndex!=(unsigned long)graphicIndex || trail.GraphicFrame!=0 ||
        trail.TrailType!=CEnginePrimitiveWeaponTrail::WEAPON_TRAIL_TYPE_CREATURE ||
        trail.InterpolationSet!=ENGINE_INTERPOLATION_SET_DEFAULT || trail.SkipPoints!=0 ||
        trail.FadeStart!=0 || trail.Alpha!=1 || trail.CurrentTime!=expectedTime || trail.FallOffTime!=100) {
        accepted=false; return;
    }
    unsigned int i=0;
    typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> Entries;
    for (Entries::const_iterator it=trail.Trail.begin(); it!=trail.Trail.end(); ++it,++i) {
        const CEnginePrimitiveWeaponTrail::CWeaponTrailEntry& e=*it;
        const float x=(float)(100*which+i);
        if(e.Top.X!=x || e.Top.Y!=x+1 || e.Top.Z!=x+2 || e.Bottom.X!=x+3 || e.Bottom.Y!=x+4 ||
                e.Bottom.Z!=x+5 || e.CreationTime!=x+6) accepted=false;
    }
    if(i!=geometry[which]) accepted=false;
}

static bool run(unsigned int flashes, long frame, long fps, long graphic, unsigned int sequence)
{
    void* vtable[32]={0};
#ifdef _MSC_VER
    vtable[20]=(void*)&Render;
#else
    vtable[21]=(void*)&Render;
#endif
    putPointer(engine.bytes,vtable); expectedReceiver=engine.bytes;
    putPointer(info.bytes+0x34,engine.bytes); putPointer(component.bytes+4,parent.bytes);
    putPointer(scene.bytes+0x20,definitions.bytes);
    putPointer(scene.bytes+0x24,simulatedWorld.bytes);
    putPointer(definitions.bytes+0xd0,definition.bytes);
    memcpy(definition.bytes+offsetof(CGlobalDef, GraphicWeaponTrail),&graphic,sizeof(graphic));
    const unsigned __int64 id=((unsigned __int64)(sequence+7)<<32)|(0x89abcdefU+sequence);
    memcpy(parent.bytes+0x18,&id,sizeof(id));
    *frameLocation=frame; *fpsLocation=fps;
    NCreatureHitNotification::CFlash entries[7];
    for (unsigned i=0;i<flashes;++i) {
        entries[i].CreationFrame=frame-(long)i-2;
        geometry[i]=(sequence+i*3)%5;
        for(unsigned j=0;j<geometry[i];++j) {
            float x=(float)(i*100+j);
            CEnginePrimitiveWeaponTrail::CWeaponTrailEntry e(C3DVector(x,x+1,x+2),C3DVector(x+3,x+4,x+5),x+6);
            entries[i].FlashGeometry.push_back(e);
        }
    }
    putPointer(component.bytes+0xc,entries);
    putPointer(component.bytes+0x10,entries+flashes);
    putPointer(component.bytes+0x14,entries+7);
    seen=0; total=flashes; accepted=true; graphicIndex=graphic;
    expectedTime=(float)((double)frame/fps);
    unsigned nodes=flashes; for (unsigned i=0;i<flashes;++i) nodes+=geometry[i];
    Scrub(); freed=0; watching=true;
    reinterpret_cast<CTCCreatureHitNotification*>(component.bytes)->DrawHitNotification(
        *reinterpret_cast<const CEnginePrimitivePrepareInfo*>(info.bytes));
    watching=false;
    if (seen!=flashes || !accepted || freed!=nodes) return false;
    for (unsigned i=0;i<flashes;++i) {
        unsigned n=0;
        for(std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::const_iterator it=entries[i].FlashGeometry.begin();
                it!=entries[i].FlashGeometry.end();++it) ++n;
        if(n!=geometry[i] || entries[i].CreationFrame!=frame-(long)i-2) return false;
    }
    return true;
}

extern "C" void BindHitFixtureFrame(long* address) { frameLocation=address; }
int main()
{
    const long frames[]={0,1,-7,45,16777217};
    const long rates[]={1,24,30,60};
    const long graphics[]={0,-1,73};
    unsigned int tested=0;
    for(unsigned n=0;n<=7;++n) for(unsigned f=0;f<5;++f) for(unsigned r=0;r<4;++r) for(unsigned g=0;g<3;++g) {
        if(!run(n,frames[f],rates[r],graphics[g],tested++)) return 1;
    }
    printf("00864ff0_TEST PASS %u\n",tested);
    return 0;
}