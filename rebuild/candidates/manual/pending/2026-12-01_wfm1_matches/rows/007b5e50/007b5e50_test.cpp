#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#define FABLE_RETAIL_ASSERT(condition) assert(condition)
struct FixtureString {
    const char* text;
    FixtureString(const char* value) : text(value) {}
};
const FixtureString MAIN_FOCAL_POSITION_NAME("fixture-focal-point");
static const float g_OnGroundTolerance=0.05f;

struct FixtureCoord {
    long x,y;
    FixtureCoord(long x_value,long y_value) : x(x_value),y(y_value) {}
};
struct FixtureVector {
    float X,Y,Z;
    FixtureVector(float x,float y,float z) : X(x),Y(y),Z(z) {}
    FixtureCoord ToC2DCoordI() const { return FixtureCoord(static_cast<long>(X),static_cast<long>(Y)); }
};
static bool SameVector(const FixtureVector& a,const FixtureVector& b)
{
    return a.X==b.X && a.Y==b.Y && a.Z==b.Z;
}
struct FixtureBox {
    long left,top,right,bottom;
    FixtureBox(const FixtureCoord& point,long radius)
        : left(point.x-radius),top(point.y-radius),right(point.x+radius),bottom(point.y+radius) {}
};
static long FixtureCeil(float value)
{
    assert(value==1.5f);
    return 2;
}

struct FixtureParticle;
enum FixtureEvent { Splash, RippleCreated, WaterfallCreated, RippleEnded, RippleAttached,
                   WaterfallAttached, WaterfallKilled, MarkerLookup, MarkerScan };
static std::vector<FixtureEvent> Events;

struct FixtureGraphic {
    FixtureVector GetStaticFocalPos() const { return FixtureVector(50,60,70); }
};

struct FixtureThing {
    FixtureVector position;
    FixtureGraphic graphic;
    FixtureParticle* particle;
    bool dead;

    FixtureThing() : position(3.75f,-2.25f,9.0f),particle(0),dead(false) {}
    const FixtureVector& GetPos() const { return position; }
    FixtureGraphic* GetTCGraphicAppearance() { return &graphic; }
    bool GetTC(FixtureParticle** out) { *out=particle; return particle!=0; }
    void Kill(bool kill_now)
    {
        assert(kill_now && !dead);
        dead=true;
        Events.push_back(WaterfallKilled);
    }
};
struct FixtureCreature : FixtureThing {
    FixtureVector GetHeadPos(bool adjusted) const
    {
        assert(!adjusted);
        return FixtureVector(30,40,50);
    }
};
static FixtureCreature* Parent;
static FixtureThing* RippleResult;
static FixtureThing* WaterfallResult;
static float WaterHeight;
static bool MarkerPresent;

struct FixtureParticle {
    enum { AF_MOVING=8, AF_ATTACH_HELPER=4, AF_FLOAT_ON_WATER=64 };
    static FixtureThing* Create(const FixtureString& name,const FixtureVector& point,bool small_splash)
    {
        if (!strcmp(name.text,"SMALL_SPLASH")) {
            assert(small_splash && SameVector(point,FixtureVector(Parent->position.X,Parent->position.Y,WaterHeight)));
            Events.push_back(Splash);
            return 0;
        }
        assert(!small_splash);
        if (!strcmp(name.text,"WADE_TEST")) {
            assert(SameVector(point,FixtureVector(50,60,70)));
            Events.push_back(RippleCreated);
            return RippleResult;
        }
        assert(!strcmp(name.text,"WATERFALLSPLASH") && SameVector(point,FixtureVector(30,40,50)));
        Events.push_back(WaterfallCreated);
        return WaterfallResult;
    }
    void EnterTimelineEnd() { Events.push_back(RippleEnded); }
    void AttachToThing(FixtureThing& parent,long flags,const FixtureString& focal,long index,float offset)
    {
        assert(&parent==Parent && index==0 && offset==0.0f);
        if (flags==(AF_MOVING|AF_FLOAT_ON_WATER)) {
            assert(!strcmp(focal.text,""));
            Events.push_back(RippleAttached);
        } else {
            assert(flags==(AF_MOVING|AF_ATTACH_HELPER) && !strcmp(focal.text,MAIN_FOCAL_POSITION_NAME.text));
            Events.push_back(WaterfallAttached);
        }
    }
};
template<class T> struct FixturePointer {
    T* value;
    FixturePointer(T* ptr=0) : value(ptr) {}
    T* Get() const { return value; }
    T* operator->() const { assert(value); return value; }
};
static bool IS_THING_ALIVE(FixtureThing* thing) { return thing && !thing->dead; }
static bool IS_THING_ALIVE(const FixturePointer<FixtureThing>& thing) { return IS_THING_ALIVE(thing.Get()); }
static const FixtureCreature* GFDebugDynamicCast(FixtureThing* thing,const FixtureCreature*)
{
    assert(thing==Parent);
    return static_cast<const FixtureCreature*>(thing);
}
struct FixtureDefinitionManager {
    static FixtureDefinitionManager& Get()
    {
        static FixtureDefinitionManager manager;
        return manager;
    }
    long GetDefGlobalIndexFromName(const FixtureString& name) const
    {
        assert(!strcmp(name.text,"MARKER_WATERFALL_SPOT"));
        Events.push_back(MarkerLookup);
        return 41;
    }
};
struct FixtureDefFilter {
    long index;
    explicit FixtureDefFilter(long def_index) : index(def_index) {}
};
struct FixtureRangeFilter {
    FixtureVector centre;
    float range;
    FixtureRangeFilter(const FixtureVector& point,float radius) : centre(point),range(radius) {}
};
struct FixtureFilters {
    FixtureDefFilter def;
    FixtureRangeFilter range;
    FixtureFilters(const FixtureDefFilter& first,const FixtureRangeFilter& second) : def(first),range(second) {}
};
static FixtureFilters GFFilter_Bind2(const FixtureDefFilter& def,const FixtureRangeFilter& range)
{
    return FixtureFilters(def,range);
}
struct FixtureWorld {
    FixtureWorld& GetThingSearchTools() { return *this; }
    template<class T> void GetAllThingsInRoughArea(const FixtureBox& area,const FixtureFilters& filter,std::vector<T*>& out)
    {
        assert(area.left==1 && area.top==-4 && area.right==5 && area.bottom==0);
        assert(filter.def.index==41 && SameVector(filter.range.centre,Parent->position) && filter.range.range==1.5f);
        assert(out.empty());
        Events.push_back(MarkerScan);
        if (MarkerPresent)
            out.push_back(Parent);
    }
};
class FixtureWader {
public:
    FixturePointer<FixtureThing> PParticle,PWaterfallParticle;
    bool OldWade;
    bool RippleInput,WadeInput;
    FixtureWorld world;
    FixtureWader() : OldWade(false),RippleInput(false),WadeInput(false) {}
    FixtureThing& GetParentThing() { return *Parent; }
    FixtureWorld& GetWorld() { return world; }
    void IsInWater(bool& ripple,bool& wade,float& height) const
    {
        assert(!ripple && !wade && height==0.0f);
        ripple=RippleInput;
        wade=WadeInput;
        height=WaterHeight;
    }
    void FrameUpdate();
};

void FixtureWader::FrameUpdate()
{
    bool ripple = false;
    bool wade = false;
    float water_height = 0.0f;
    IsInWater(ripple,wade,water_height);

    if (!OldWade && wade) {
        FixtureVector particle_pos = GetParentThing().GetPos();
        particle_pos.Z = water_height;
        FixtureParticle::Create("SMALL_SPLASH",particle_pos,true);
    }
    OldWade = wade;

    if (PParticle.Get()) {
        if (!ripple) {
            FixtureParticle* ptcd_particle_emitter = 0;
            if (!PParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->EnterTimelineEnd();
            PParticle = FixturePointer<FixtureThing>(0);
        }
    } else if (ripple) {
        PParticle = FixturePointer<FixtureThing>(FixtureParticle::Create(
            "WADE_TEST",GetParentThing().GetTCGraphicAppearance()->GetStaticFocalPos(),false));
        if (IS_THING_ALIVE(PParticle.Get())) {
            FixtureParticle* ptcd_particle_emitter = 0;
            if (!PParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->AttachToThing(GetParentThing(),
                FixtureParticle::AF_MOVING | FixtureParticle::AF_FLOAT_ON_WATER,"",0,0.0f);
        }
    }

    bool waterfall = false;
    if (water_height > g_OnGroundTolerance) {
        std::vector<FixtureThing*> markers;
        long def_index = FixtureDefinitionManager::Get().GetDefGlobalIndexFromName("MARKER_WATERFALL_SPOT");
        FixtureBox scan_area(GetParentThing().GetPos().ToC2DCoordI(),FixtureCeil(1.5f));
        GetWorld().GetThingSearchTools().GetAllThingsInRoughArea<FixtureThing>(
            scan_area,GFFilter_Bind2(FixtureDefFilter(def_index),
                FixtureRangeFilter(GetParentThing().GetPos(),1.5f)),markers);
        waterfall = !markers.empty();
    }

    if (IS_THING_ALIVE(PWaterfallParticle)) {
        if (!waterfall) {
            PWaterfallParticle->Kill(true);
            PWaterfallParticle = FixturePointer<FixtureThing>(0);
        }
    } else if (waterfall) {
        const FixtureCreature& thing_creature = *GFDebugDynamicCast(&GetParentThing(),(const FixtureCreature*)0);
        PWaterfallParticle = FixturePointer<FixtureThing>(FixtureParticle::Create(
            "WATERFALLSPLASH",thing_creature.GetHeadPos(false),false));
        if (IS_THING_ALIVE(PWaterfallParticle)) {
            FixtureParticle* ptcd_particle_emitter = 0;
            if (!PWaterfallParticle->GetTC(&ptcd_particle_emitter))
                FABLE_RETAIL_ASSERT(false);
            ptcd_particle_emitter->AttachToThing(GetParentThing(),
                FixtureParticle::AF_MOVING | FixtureParticle::AF_ATTACH_HELPER,MAIN_FOCAL_POSITION_NAME,0,0.0f);
        }
    }
}

static void Step(FixtureWader& wader,bool ripple,bool wade,float height,bool marker,
                 const FixtureEvent* events,unsigned count)
{
    wader.RippleInput=ripple;
    wader.WadeInput=wade;
    WaterHeight=height;
    MarkerPresent=marker;
    Events.clear();
    wader.FrameUpdate();
    assert(wader.OldWade==wade);
    assert(Events.size()==count);
    for (unsigned k=0;k<count;++k)
        assert(Events[k]==events[k]);
}

int main()
{
    FixtureCreature parent;
    Parent=&parent;
    FixtureThing ripple,waterfall;
    FixtureParticle ripple_particle,waterfall_particle;
    ripple.particle=&ripple_particle;
    waterfall.particle=&waterfall_particle;
    RippleResult=&ripple;
    WaterfallResult=&waterfall;
    FixtureWader wader;

    Step(wader,false,false,0.0f,false,0,0);
    Step(wader,false,false,g_OnGroundTolerance,true,0,0);
    const FixtureEvent first[]={Splash,RippleCreated,RippleAttached,MarkerLookup,MarkerScan};
    Step(wader,true,true,0.5f,false,first,5);
    assert(wader.PParticle.Get()==&ripple && !wader.PWaterfallParticle.Get());

    const FixtureEvent marker[]={MarkerLookup,MarkerScan};
    Step(wader,true,true,0.5f,false,marker,2);
    const FixtureEvent stop_ripple[]={RippleEnded};
    Step(wader,false,false,0.0f,false,stop_ripple,1);
    assert(!wader.PParticle.Get());

    RippleResult=0;
    const FixtureEvent no_ripple_result[]={RippleCreated};
    Step(wader,true,false,0.0f,false,no_ripple_result,1);
    RippleResult=&ripple;
    ripple.dead=true;
    Step(wader,true,false,0.0f,false,no_ripple_result,1);
    assert(wader.PParticle.Get()==&ripple);
    Step(wader,false,false,0.0f,false,stop_ripple,1);
    ripple.dead=false;

    const FixtureEvent begin_waterfall[]={MarkerLookup,MarkerScan,WaterfallCreated,WaterfallAttached};
    Step(wader,false,false,0.5f,true,begin_waterfall,4);
    assert(wader.PWaterfallParticle.Get()==&waterfall);
    Step(wader,false,false,0.5f,true,marker,2);

    const FixtureEvent stop_waterfall[]={MarkerLookup,MarkerScan,WaterfallKilled};
    Step(wader,false,false,0.5f,false,stop_waterfall,3);
    assert(!wader.PWaterfallParticle.Get() && waterfall.dead);

    const FixtureEvent dead_waterfall[]={MarkerLookup,MarkerScan,WaterfallCreated};
    Step(wader,false,false,0.5f,true,dead_waterfall,3);
    assert(wader.PWaterfallParticle.Get()==&waterfall);
    WaterfallResult=0;
    Step(wader,false,false,0.5f,true,dead_waterfall,3);
    assert(!wader.PWaterfallParticle.Get());

    WaterfallResult=&waterfall;
    waterfall.dead=false;
    const FixtureEvent both[]={Splash,RippleCreated,RippleAttached,MarkerLookup,MarkerScan,
                               WaterfallCreated,WaterfallAttached};
    Step(wader,true,true,0.5f,true,both,7);
    const FixtureEvent both_end[]={RippleEnded,WaterfallKilled};
    Step(wader,false,false,0.0f,false,both_end,2);
    assert(!wader.PParticle.Get() && !wader.PWaterfallParticle.Get());
    puts("007b5e50_TEST PASS");
}
