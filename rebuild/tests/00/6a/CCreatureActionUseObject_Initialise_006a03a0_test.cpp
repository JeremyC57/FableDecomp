#include <math.h>
#include <new>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Layout of the services the selected VC7.1 method calls. The fixture owns each
// string payload permanently, so its destructor counts releases without freeing it.
struct Payload { const char* Data; long Length; };
class CCharString { public:
    Payload* P;
    explicit CCharString(Payload* p=0):P(p) {}
    ~CCharString();
    bool operator==(const CCharString& rhs) const {
        if(P==rhs.P) return true;
        return P && rhs.P && P->Length==rhs.P->Length && !strcmp(P->Data,rhs.P->Data);
    }
};
static Payload Words[]={{"A",1},{"A",1},{"B",1},{"AA",2},{"Use",3}};
extern const CCharString ACTION_POINT(&Words[4]);
static int LiveNames, Released;
CCharString::~CCharString() { if(LiveNames) ++Released; }

namespace std {
template<class T> class allocator {};
template<class T,class Alloc=allocator<T> > class vector { public:
    T *First,*Last,*Limit;
    vector():First(0),Last(0),Limit(0) {}
    ~vector() { for(T* p=First;p!=Last;++p)p->~T(); free(First); }
    T* begin() { return First; }
    T* end() { return Last; }
    bool empty() const { return First==Last; }
    unsigned size() const { return First ? unsigned(Last-First) : 0; }
    T& operator[](unsigned i) { return First[i]; }
};
template<class Iter> void __fastcall sort(Iter,Iter);
#ifndef FABLE_TEST_NATIVE_SERVICES
template<class Iter> void __fastcall sort(Iter first,Iter last) {
    for(Iter i=first;i!=last;++i) {
        for(Iter p=i;p!=first && (p->P && (p-1)->P ? strcmp(p->P->Data,(p-1)->P->Data)<0 : !p->P && (p-1)->P);--p) {
            Payload* temp=p->P;p->P=(p-1)->P;(p-1)->P=temp;
        }
    }
}
template void __fastcall sort(CCharString*,CCharString*);
#else
template<class T> struct less {};
template<class Iter,class T,class Size,class Compare>
void __fastcall __introsort_loop(Iter first,Iter last,T*,Size depth,Compare) {}
template<class Iter,class Compare>
void __fastcall __insertion_sort(Iter first,Iter last,Compare) {
    for(Iter i=first;i!=last;++i) {
        Iter p=i;
        while(p!=first && (p->P && (p-1)->P ? strcmp(p->P->Data,(p-1)->P->Data)<0 : !p->P && (p-1)->P)) {
            Payload* temp=p->P;p->P=(p-1)->P;(p-1)->P=temp;--p;
        }
    }
}
template<class Iter,class Compare> void __fastcall __unguarded_insertion_sort(Iter first,Iter last,Compare c) { __insertion_sort(first,last,c); }
template void __fastcall __introsort_loop(CCharString*,CCharString*,CCharString*,int,less<CCharString>);
template void __fastcall __insertion_sort(CCharString*,CCharString*,less<CCharString>);
template void __fastcall __unguarded_insertion_sort(CCharString*,CCharString*,less<CCharString>);
#endif
}
class C2DCoordI { public: long X,Y; };
class C3DVector { public:
    float X,Y,Z;
    C3DVector operator-(const C3DVector& b) const { C3DVector r={X-b.X,Y-b.Y,Z-b.Z};return r; }
    float GetSquaredMagnitude2D() const { return X*X+Y*Y; }
    C2DCoordI ToC2DCoordI() const { C2DCoordI v={(long)X,(long)Y};return v; }
};
class CRightHandedSet { public: float Components[6]; };
class CTCPhysicsBase;
namespace NGraphicAppearance { class CTCGraphicAppearance; }
class CBaseObject { public:};
class CThing: public CBaseObject { public:
    char Pad[0x60]; CTCPhysicsBase* Physics; NGraphicAppearance::CTCGraphicAppearance* Graphic;
    C3DVector Position;
    CTCPhysicsBase* GetPhysicsTC() { return Physics; }
    NGraphicAppearance::CTCGraphicAppearance* GetTCGraphicAppearance() {return Graphic;}
    const C3DVector& GetPos() const;
};
class CThingCreatureBase: public CThing { public: static float __fastcall GetPersonalSpaceRadius(); };
struct CBaseIntelligentPointer {
    CBaseObject* Target; long Pad;
    CBaseObject* GetPItem() const;
};
template<class T> class CIntelligentPointer: public CBaseIntelligentPointer { public:
    T* operator->() const { return static_cast<T*>(GetPItem()); }
};
class CCreatureActionBase { public:
    int Pad; CIntelligentPointer<CThingCreatureBase> PCreature; long TotalTime,ActionTime;
    char BaseTail[0x90];
    virtual void Initialise();
};
class CCreatureAction_UseObject: public CCreatureActionBase { public:
    CIntelligentPointer<CThing> PUsedThing; CTCPhysicsBase* PreviousPhysicsComponent;
    CRightHandedSet Dummy; C3DVector DummyPos; float Proximity;
    bool UsingDummy,MovingToDummy,TurningToDummy,AllowTurn;
    virtual void Initialise();
};
enum {MaxNames=9};
static unsigned Seed;
static int Count,Reads,Calls,Initialises,Bounds,SortError,DistanceCalls,RadiusCalls;
static float Radius;
static int Keys[MaxNames],ExpectedOrder[MaxNames],ExpectedVariant[MaxNames];
static C3DVector Positions[MaxNames];
static CThingCreatureBase Actor;
static CThing Object;
static C3DVector BoundPos;
static int Next(){Seed=1664525*Seed+1013904223;return int(Seed>>16);}
static const char* KeyText(int k){return k<0?"":Words[k].Data;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Target; }
const C3DVector& CThing::GetPos() const { ++Reads;return Position; }
#ifndef FABLE_TEST_NATIVE_SERVICES
float __fastcall CThingCreatureBase::GetPersonalSpaceRadius() { ++RadiusCalls;return Radius; }
#endif
void CCreatureActionBase::Initialise(){++Initialises;}
class CTCPhysicsBase { public:
    void GetBoundingInfo(C3DVector&,float&) const;
};
void CTCPhysicsBase::GetBoundingInfo(C3DVector& pos,float& proximity) const {
    ++Bounds;pos=BoundPos;proximity=7;
}
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void GetDummyObjectNamesStartingWith(std::vector<CCharString>&,const CCharString&) const;
    bool GetDummyObject(const CCharString&,long,unsigned long,C3DVector&,CRightHandedSet&,float) const;
};
void CTCGraphicAppearance::GetDummyObjectNamesStartingWith(std::vector<CCharString>& names,const CCharString& prefix) const {
    if(&prefix!=&ACTION_POINT) ++SortError;
    if(!Count) return;
    names.First=(CCharString*)malloc(sizeof(CCharString)*Count);names.Last=names.Limit=names.First+Count;
    for(int i=0;i<Count;++i) new(names.First+i) CCharString(Keys[i]<0?0:&Words[Keys[i]]);
}
bool CTCGraphicAppearance::GetDummyObject(const CCharString& name,long index,unsigned long flags,C3DVector& pos,CRightHandedSet& orient,float scale) const {
    int c=Calls++;
    if(c>=Count || strcmp(name.P?name.P->Data:"",KeyText(Keys[ExpectedOrder[c]])) ||
       index!=ExpectedVariant[c] || flags || scale!=1) { ++SortError;return false; }
    pos=Positions[c];
    for(int j=0;j<6;++j) orient.Components[j]=float(10*c+j);
    return (c&1)==0;
}
}
static C2DCoordI LastFrom,LastTo;
float __fastcall GFGet2DDistance(const C2DCoordI& a,const C2DCoordI& b) {
    ++DistanceCalls;LastFrom=a;LastTo=b;float x=float(a.X-b.X),y=float(a.Y-b.Y);return (float)sqrt(x*x+y*y);
}
#ifndef FABLE_TEST_LINK_SUBJECT
#define FABLE_USEOBJECT_FIXTURE
#define FABLE_RETAIL_ASSERT_ARM(c) ((void)0)
#include "006a03a0.cpp"
#endif
int main() {
    CCreatureAction_UseObject action;
    if(sizeof(action)!=0xe0 || (char*)&action.PCreature-(char*)&action!=8 ||
       (char*)&action.PUsedThing-(char*)&action!=0xa8 || (char*)&action.DummyPos-(char*)&action!=0xcc) return 1;
    CTCPhysicsBase physics;NGraphicAppearance::CTCGraphicAppearance graphic;
    for(int scenario=0;scenario<8192;++scenario) {
        Seed=scenario+1;Count=scenario%10;bool hasGraphic=(scenario%11)!=0;
        Object.Physics=&physics;Object.Graphic=hasGraphic?&graphic:0;
        action.PCreature.Target=&Actor;action.PUsedThing.Target=&Object;
        action.AllowTurn=(scenario&1)!=0;action.MovingToDummy=action.TurningToDummy=true;action.UsingDummy=false;
        action.Proximity=(scenario&2)?0:9;action.PreviousPhysicsComponent=&physics;
        for(int j=0;j<6;++j)action.Dummy.Components[j]=-17;
        Actor.Position.X=(Next()%5)-2.5f;Actor.Position.Y=(Next()%5)-2.5f;Actor.Position.Z=0;
        BoundPos.X=Actor.Position.X+(Next()%5);BoundPos.Y=2.5f;BoundPos.Z=(Next()%11)*0.5f-2.5f;
        #ifdef FABLE_TEST_NATIVE_SERVICES
        Radius=0.8f;
#else
        Radius=(scenario%9)*0.5f;
#endif
        for(int i=0;i<Count;++i) {
            Keys[i]=Next()%5-1;
            Positions[i].X=(Next()%9)-4.5f;Positions[i].Y=(Next()%9)-4.5f;Positions[i].Z=(Next()%15)*0.5f-3.5f;
            int at=i;
            while(at && strcmp(KeyText(Keys[i]),KeyText(Keys[ExpectedOrder[at-1]]))<0) {
                ExpectedOrder[at]=ExpectedOrder[at-1];--at;
            }
            ExpectedOrder[at]=i;
        }
        int best=0;
        for(int i=0;i<Count;++i) {
            ExpectedVariant[i]=i&&!strcmp(KeyText(Keys[ExpectedOrder[i]]),KeyText(Keys[ExpectedOrder[i-1]]))?ExpectedVariant[i-1]+1:0;
            if((Positions[i]-Actor.Position).GetSquaredMagnitude2D()<(Positions[best]-Actor.Position).GetSquaredMagnitude2D()) best=i;
        }
        bool bound=!hasGraphic||!Count;C3DVector want=bound?BoundPos:Positions[best];
        float proximity=bound?7+2*Radius:action.Proximity;
        Initialises=Reads=Calls=Bounds=SortError=Released=DistanceCalls=RadiusCalls=0;LiveNames=1;
        action.CCreatureAction_UseObject::Initialise();LiveNames=0;
        if(SortError||Initialises!=1||Calls!=(hasGraphic?Count:0)||Bounds!=int(bound)||Released!=Calls||
           !action.UsingDummy||action.MovingToDummy||action.TurningToDummy||action.PreviousPhysicsComponent||
           action.TotalTime!=-9||action.ActionTime!=-9||action.Proximity!=proximity||
           memcmp(&action.DummyPos,&want,sizeof(want))||DistanceCalls!=1||
#ifndef FABLE_TEST_NATIVE_SERVICES
           RadiusCalls!=1+bound||
#endif
           LastFrom.X!=long(want.X)||LastFrom.Y!=long(want.Y)||LastTo.X!=long(Actor.Position.X)||LastTo.Y!=long(Actor.Position.Y))return 2;
        for(int j=0;j<6;++j)if(action.Dummy.Components[j]!=(bound?-17:10*best+j))return 3;
        float dx=float(LastFrom.X-LastTo.X),dy=float(LastFrom.Y-LastTo.Y);
        if(Reads!=(bound?0:2*(Count-1))+1+(sqrt(dx*dx+dy*dy)<2*Radius))return 4;
    }
    puts("006a03a0_TEST PASS");return 0;
}