#ifndef FABLE_TEST_LINK_SUBJECT
// Standalone C++03 fixture for perception, nearby alerts, and the pursuit animation.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <list>

class CThing { public:
    int ID;
};

class CTCPerceiveThing { public:
    bool Aware, Direct;
    CThing* Target;
    int IndirectCalls;
    CTCPerceiveThing() : Aware(false), Direct(false), Target(0), IndirectCalls(0) {}
    bool IsAwareOfThing() const { return Aware; }
    bool IsAwarenessOfThingDirect() const { return Direct; }
    const CThing* GetPerceivedThing() const { return Target; }
    void SetAsIndirectlyAwareOfPerceivedThing() { ++IndirectCalls; }
};

class C3DVector { public: float X, Y, Z; };
class CAnimationEntry { public: int Id; };
class CSoundPair { public: explicit CSoundPair(long sound) { if(sound!=0) std::abort(); } };
enum ETCInterfaceType { TCI_PERCEIVE_THING };

struct Creature : CThing {
    C3DVector Position;
    const CTCPerceiveThing* Perception;
    CAnimationEntry Animation;
    bool AnimationQueryValid;
    int AnimationCalls;

    Creature() : Perception(0), AnimationQueryValid(false), AnimationCalls(0) {
        Position.X = 10.0f;
        Position.Y = -5.0f;
        Position.Z = 2.0f;
        Animation.Id = 25;
    }

    bool GetTC(const CTCPerceiveThing** out) const {
        *out = Perception;
        return Perception != 0;
    }

    const C3DVector& GetPos() const { return Position; }

    const CAnimationEntry& GetAnimFromName(const char* anim, long index) {
        ++AnimationCalls;
        const char alarm[] = "ALARM";
        AnimationQueryValid = index == 0;
        for (int i = 0; i < 6; ++i)
            AnimationQueryValid = AnimationQueryValid && anim[i] == alarm[i];
        return Animation;
    }
};

class C2DBoxI { public:
    long Left, Top, Right, Bottom;
    C2DBoxI() {}
    C2DBoxI(long l,long t,long r,long b) {
        Left = l;
        Top = t;
        Right = r;
        Bottom = b;
    }
};

class CThingFilter_IsPerceivingThing { public:
    const CThing& Target;
    explicit CThingFilter_IsPerceivingThing(const CThing& thing) : Target(thing) {}
};
class CThingFilter_IsNot { public:
    const CThing& Excluded;
    explicit CThingFilter_IsNot(const CThing& thing) : Excluded(thing) {}
};
template<class A, class B> class CFilter_Bind2 { public:
    const A& First;
    const B& Second;
    CFilter_Bind2(const A& a, const B& b) : First(a), Second(b) {}
};

template<class A,class B> CFilter_Bind2<A,B> GFFilter_Bind2(const A& a,const B& b) { return CFilter_Bind2<A,B>(a,b); }

class CThingSearchTools { public:
    CTCPerceiveThing Neighbor;
    const CThing* Target;
    const CThing* Excluded;
    C2DBoxI Area;
    int SearchCalls;
    CThingSearchTools() : Target(0), Excluded(0), SearchCalls(0) {}

    template<class T, class Filter, class Container>
    void GetAllTCsInRoughArea(const C2DBoxI& area, const Filter& filter, Container& output) {
        ++SearchCalls;
        Target = &filter.First.Target;
        Excluded = &filter.Second.Excluded;
        Area = area;
        output.push_back(&Neighbor);
    }
};

class CThingManager { public:
    CThingSearchTools Search;
    CThingSearchTools& GetThingSearchTools() { return Search; }
};

class CCreatureAction_PlayAnimation { public:
    bool ArgumentsValid;
    CCreatureAction_PlayAnimation(Creature&, const CAnimationEntry& entry, const CSoundPair&,
        bool a, bool b, bool c, long d, long e)
        : ArgumentsValid(entry.Id == 25 && !a && b && !c && d == 0 && e == 0) {}
};

template<class T> class CIntelligentPointer { public:
    T* Object;
    explicit CIntelligentPointer(T* object) : Object(object) {}
};

struct CAIStateGroup_SeekPerceivedThing {
    Creature Actor;
    CThingManager Manager;
    const CThing* Facing;
    int AnimationActions, MoveCalls;
    bool ActionValid;

    CAIStateGroup_SeekPerceivedThing() : Facing(0), AnimationActions(0), MoveCalls(0), ActionValid(false) {}
    Creature& GetCreature() { return Actor; }
    CThingManager& GetThingManager() { return Manager; }
    void AIAction_PerformActionTargetFaceAndWait(const CCreatureAction_PlayAnimation& action,
        CIntelligentPointer<const CThing> target, bool flag) {
        ++AnimationActions;
        Facing = target.Object;
        ActionValid = action.ArgumentsValid && !flag && MoveCalls < AnimationActions;
    }
    void RunToPerceivedThingPosition() { ++MoveCalls; }
    void Update();
};

#define FABLE_SEEK_PERCEPTION_FIXTURE
#include "0091b570.cpp"

int main()
{
    CAIStateGroup_SeekPerceivedThing owner;
    CTCPerceiveThing perception;
    CThing target = { 12 };
    perception.Target = &target;
    owner.Update();
    bool ok = owner.AnimationActions == 0 && owner.MoveCalls == 0;
    owner.Actor.Perception = &perception;
    owner.Update();
    ok = ok && owner.AnimationActions == 0 && owner.MoveCalls == 0;
    perception.Aware = true;
    owner.Update();
    CThingSearchTools& search = owner.Manager.Search;
    ok = ok && search.SearchCalls == 0 && owner.ActionValid
        && owner.Actor.AnimationQueryValid && owner.Facing == &target && owner.MoveCalls == 1;
    perception.Direct = true;
    owner.Update();
    ok = ok && search.SearchCalls == 1 && search.Neighbor.IndirectCalls == 1
        && search.Excluded == &owner.Actor && search.Target == &target
        && search.Area.Left == 2 && search.Area.Top == -13 && search.Area.Right == 18 && search.Area.Bottom == 3
        && owner.AnimationActions == 2 && owner.MoveCalls == 2 && owner.ActionValid;
    std::puts(ok ? "0091b570_TEST PASS" : "0091b570_TEST FAIL");
    return ok ? 0 : 1;
}

#else
#include <assert.h>
#include <stdio.h>
#include <string.h>

class CBaseObject {};
class C3DVector { public: float X,Y,Z; };
class CThing { public: const C3DVector& GetPos() const; };
class CAnimationEntry {};
class CCharString {
public:
    CCharString(const char*,long);
    ~CCharString();
    const char* Text;
};
class CThingCreatureBase: public CThing { public: const CAnimationEntry& GetAnimFromName(const CCharString&,long) const; };
class CTCPerceiveThing {
public:
    bool IsAwarenessOfThingDirect() const;
    const CThing* GetPerceivedThing() const;
    void SetAsIndirectlyAwareOfPerceivedThing();
};
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    void SetPItem(CBaseObject*);
    CBaseObject* Item;
};
template<class T> class CIntelligentPointer: public CBaseIntelligentPointer {};
class CSoundPair { public: long FirstSound, LastSound; };
class CCreatureActionBase { public: virtual ~CCreatureActionBase(); };
class CCreatureAction_PlayAnimation: public CCreatureActionBase {
public:
    CCreatureAction_PlayAnimation(CThingCreatureBase&,const CAnimationEntry&,const CSoundPair&,bool,bool,bool,long,long);
};
class C2DBoxI { public: long TLX,TLY,BRX,BRY; };
namespace NThingMap {
    class CThingMap {};
    class CLayerInfo { public: long Size, ScaleShift, UsedColour, UnusedColour; };
    extern const CLayerInfo LayerInfo[]={{1,0,0,0}};
    long MaxLayers=1;
}
namespace std { template<class T> class allocator; template<class T,class A=allocator<T> > class vector; }
class CThingSearchTools {
public:
    static unsigned long NoLookups, NoThingsScanned, SearchID;
protected:
    void GetAllThingMapsInArea(const C2DBoxI&,std::vector<NThingMap::CThingMap*>&) const;
    C2DBoxI ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap&, const C2DBoxI&) const;
};
class CThingFilter_IsPerceivingThing { public: const CThing& Target; bool operator()(const CThing&) const; };
class CThingFilter_IsNot { public: const CThing& Excluded; bool operator()(const CThing&) const; };
class CThingManager { public: CThingSearchTools& GetThingSearchTools(); };
enum EAIActionReturn { Done };
class CAIStateGroupBase {
protected:
    EAIActionReturn AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase&,CIntelligentPointer<const CThing>,bool);
};
class CAIStateGroup_SeekPerceivedThing: public CAIStateGroupBase {
public:
    virtual void Update();
private:
    void RunToPerceivedThingPosition();
};

static unsigned long groupStorage[16],brainStorage[16],things[3][32],components[3][28],entries[3][2];
static unsigned long managerStorage[8], searchStorage[8],mapStorage[14],levelInfo[5],cellLevel[3],cell, nodes[4][4],mapwho[3][24], maps[1];
static CAnimationEntry animation;
static C3DVector pos;
static unsigned searches,firstPreds,secondPreds,alerts[3],animations,actions,moves,positions,destructions;
static unsigned matchBits;
static const CCreatureActionBase* builtAction;
static CThing* thing(unsigned i) { return reinterpret_cast<CThing*>(things[i]); }
static CTCPerceiveThing* perception(unsigned i) { return reinterpret_cast<CTCPerceiveThing*>(components[i]); }
static unsigned word(const void* p) { return reinterpret_cast<unsigned>(p); }
static const CThing* subject;

unsigned long CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned, CThingSearchTools::SearchID;
CBaseIntelligentPointer::CBaseIntelligentPointer():Item(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { Item=p; }
CCharString::CCharString(const char* text,long len):Text(text) { assert(len==-1 && strcmp(text,"ALARM")==0); }
CCharString::~CCharString() {}
const C3DVector& CThing::GetPos() const { assert(this==thing(0)); ++positions;return pos; }
const CThing* CTCPerceiveThing::GetPerceivedThing() const { assert(this==perception(0));return subject; }
bool CTCPerceiveThing::IsAwarenessOfThingDirect() const { assert(this==perception(0));return components[0][0x30/4]!=0; }
void CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing() {
    for(unsigned i=0;i!=3;++i) if(this==perception(i)) { ++alerts[i];return; }
    assert(false);
}
const CAnimationEntry& CThingCreatureBase::GetAnimFromName(const CCharString& name,long n) const {
    assert(this==thing(0) && n==0 && strcmp(name.Text,"ALARM")==0);++animations;return animation;
}
CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& c,const CAnimationEntry& entry,
    const CSoundPair& sound,bool a,bool b,bool d,long e,long f) {
    assert(&c==thing(0) && &entry==&animation && sound.FirstSound==0 && sound.LastSound==0);
    assert(!a && b && !d && !e && !f && animations==1 && !builtAction);builtAction=this;
}
CCreatureActionBase::~CCreatureActionBase() { assert(this==builtAction && moves==1);++destructions;builtAction=0; }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase& action,CIntelligentPointer<const CThing> t,bool stop) {
    assert(&action==builtAction && !stop && reinterpret_cast<CThing*>(t.Item)==subject && !moves);++actions;return Done;
}
void CAIStateGroup_SeekPerceivedThing::RunToPerceivedThingPosition() { assert(actions==1 && builtAction);++moves; }
CThingSearchTools& CThingManager::GetThingSearchTools() {
    assert(word(this)==word(managerStorage));return *reinterpret_cast<CThingSearchTools*>(searchStorage);
}
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& area,std::vector<NThingMap::CThingMap*>& result) const {
    assert(word(this)==word(searchStorage) && word(&result)==word(searchStorage+3));++searches;
    assert(area.TLX==(long)(pos.X-8) && area.TLY==(long)(pos.Y-8) && area.BRX==(long)(pos.X+8) && area.BRY==(long)(pos.Y+8));
    unsigned long* out=reinterpret_cast<unsigned long*>(&result);
    out[0]=word(maps);out[1]=word(maps+1);out[2]=word(maps+1);
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& map,const C2DBoxI&) const {
    assert(word(&map)==word(mapStorage));C2DBoxI box={0,0,1,1};return box;
}
bool CThingFilter_IsPerceivingThing::operator()(const CThing& c) const {
    assert(&Target==subject);++firstPreds;
    for(unsigned i=0;i!=3;++i) if(&c==thing(i)) return (matchBits & (1U<<i))!=0;
    assert(false);return false;
}
bool CThingFilter_IsNot::operator()(const CThing& c) const { assert(&Excluded==thing(0));++secondPreds;return &c!=&Excluded; }

int main() {
    groupStorage[1]=word(brainStorage);brainStorage[6]=word(thing(0));brainStorage[7]=word(managerStorage);
    maps[0]=word(mapStorage);mapStorage[1]=word(levelInfo);mapStorage[5]=word(cellLevel);levelInfo[1]=1;levelInfo[2]=1;
    cellLevel[0]=word(&cell);cell=word(nodes[0]);
    for(unsigned mask=0;mask<1024;++mask) {
        bool present=(mask&1)!=0,aware=(mask&2)!=0,direct=(mask&4)!=0;
        matchBits=(mask>>3)&7U;
        bool active=present && aware, scan=active && direct;
        subject=thing(1+((mask>>6)&1));pos.X=(mask&128)?-9.75f:16.5f;pos.Y=(mask&256)?-2.25f:10.75f;pos.Z=0.0f;
        for(unsigned i=0;i!=3;++i) {
            entries[i][0]=52;entries[i][1]=word(perception(i));
            things[i][0x24/4]=(i==0 && !present) || (i==2 && !(mask&512))?0:1U<<20;
            things[i][0x44/4]=word(entries[i]);things[i][0x48/4]=word(entries[i]+2);
            mapwho[i][1]=word(thing(i));mapwho[i][0x4c/4]=0;
            nodes[i][0]=word(mapwho[i]);nodes[i][1]=word(nodes[i+1]);
            alerts[i]=0;
        }
        nodes[3][0]=word(mapwho[1]);nodes[3][1]=0;
        components[0][0x18/4]=aware?0x3f800000:0;components[0][0x30/4]=direct?1:0;
        firstPreds=secondPreds=positions=searches=animations=actions=moves=destructions=0;
        reinterpret_cast<CAIStateGroup_SeekPerceivedThing*>(groupStorage)->CAIStateGroup_SeekPerceivedThing::Update();
        assert(animations==active && actions==active && moves==active && destructions==active);
        assert(searches==scan && positions==scan && !alerts[0]);
        assert(alerts[1]==(scan && (matchBits&2)) && alerts[2]==(scan && (mask&512) && (matchBits&4)));
        assert(firstPreds==(scan?2+((mask&512)!=0):0) && secondPreds==(scan?((matchBits&1)!=0)+((matchBits&2)!=0)+((mask&512)!=0 && (matchBits&4)!=0):0));
    }
    puts("0091b570_TEST PASS");return 0;
}

#endif