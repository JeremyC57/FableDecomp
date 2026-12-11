#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
struct Vec { float x,y,z; };
struct Data { void* object; unsigned count; };
struct Thing { void* table; Data* record; };
struct Point { void* table; Data* record; long index; Vec pos; long frame; };
struct Fov { Vec from,direction; float cosFov,fov; bool test3D; };
struct Range { const Vec* pos; float distance; };
struct Locked { Thing* thing; };
// A binder stores references. Its negated predicate stores a copy of Locked.
struct Filters { Fov* fov; Range* range; Locked* locked; };
extern "C" {
    Point* __fastcall Scan(Point*,Point*,Filters,const void*);
    Point* __fastcall Find(Point*,Point*,Filters);
    Point* __fastcall Remove(Point*,Point*,Filters);
    Point* __fastcall Copy(Point*,Point*,Point*,Filters);
    bool __fastcall Far(const Range*,void*,const Point*);
    bool __fastcall FovTest(const Fov*,void*,const Point*);
    void Unexpected(){std::abort();}
}
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
unsigned long GFastOneOverSqrtTable[128];
static unsigned checks;
static void checked(bool value,unsigned line) {
    if (!value) { std::printf("range failure %u at line %u\n",checks,line); std::exit(1); }
    ++checks;
}
#define require(x) checked((x),__LINE__)
static float distance2(const Vec& a,const Vec& b) {
    const float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
    return x*x+y*y+z*z;
}
static bool visible(const Fov& f,const Vec& p) {
    if (distance2(f.from,p)<0.01f) return true;
    double x=p.x-f.from.x,y=p.y-f.from.y,z=f.test3D?p.z-f.from.z:0.0;
    double len=std::sqrt(x*x+y*y+z*z);
    const double dot = len>0 ? (x*f.direction.x+y*f.direction.y+z*f.direction.z)/len : 0;
    return dot>f.cosFov;
}
static const Vec positions[]={{0,0,0},{3,4,0},{-3,4,0},{0,0,5},{0,-4,3},{1,0,0},{-1,0,0},{4,0,-3},{0.0625f,0,0}};
static Thing objects[16];
static Data refs[16];
static void reset(Point* points,unsigned seed) {
    for(unsigned i=0;i<16;++i) {
        unsigned which=(seed+i*5)%12;
        points[i].table=0;points[i].record=which==0?0:refs+i;
        points[i].index=i;points[i].frame=71-i;points[i].pos=positions[(i*7+seed)%9];
        refs[i].object=which==1?0:objects+i;refs[i].count=100;objects[i].table=0;objects[i].record=refs+i;
    }
}
static void comparePoint(const Point& p,unsigned i,unsigned seed) {
    require(p.index==long(i) && p.frame==long(71-i));
    require(distance2(p.pos,positions[(i*7+seed)%9])==0);
    require(p.record==((seed+i*5)%12<2?0:refs+i));
}
int main() {
    for(unsigned i=0;i<128;++i) {
        const float x=(i<64?2.f:1.f)*(1.f+((i&63)+0.5f)/64.f);
        const float inverse=1.f/float(std::sqrt(x));unsigned bits;
        std::memcpy(&bits,&inverse,4);GFastOneOverSqrtTable[i]=(bits>>15)&255;
    }
    unsigned scenarios=0,found=0,retained=0,tag=0;
    const Vec origins[]={{0,0,0},{1,0,0},{-2,3,1}};
    const Vec dirs[]={{1,0,0},{0,-1,0},{0,0,1}};
    const float limits[]={0.f,1.f,5.f,-5.f,7.f};
    for(unsigned seed=0;seed<135;++seed) {
        Fov f={origins[seed%3],dirs[(seed/3)%3],(seed&1)?0.125f:-0.125f,0,(seed&2)!=0};
        Range r={origins+(seed/7)%3,limits[(seed/2)%5]};
        Locked locked={seed%4==0?0:objects+seed%16};Filters filters={&f,&r,&locked};
        for(unsigned first=0;first<3;++first) for(unsigned n=0;n<=13;++n) {
            Point points[16],out[16]={0};bool reject[16]={0};unsigned keep[16],count=0,firstHit=first+n;
            reset(points,seed);
            for(unsigned i=first;i<first+n;++i) {
                const bool isFar=distance2(*r.pos,points[i].pos)>r.distance*r.distance;
                const bool inFov=visible(f,points[i].pos);
                require(Far(&r,0,points+i)==isFar);
                require(FovTest(&f,0,points+i)==inFov);
                void* object=points[i].record?points[i].record->object:0;
                reject[i]=inFov && isFar && object!=locked.thing;
                if(!reject[i])keep[count++]=i;
                else if(firstHit==first+n)firstHit=i;
            }
            Point* const last=points+first+n;
            require(Scan(points+first,last,filters,&tag)==points+firstHit);
            require(Find(points+first,last,filters)==points+firstHit);
            reset(points,seed);
            require(Copy(points+first,last,out,filters)==out+count);
            for(unsigned i=0;i<count;++i)comparePoint(out[i],keep[i],seed);
            reset(points,seed);
            require(Remove(points+first,last,filters)==points+first+count);
            for(unsigned i=0;i<count;++i) {
                const Point& p=points[first+i];
                require(p.index==long(keep[i]) && p.frame==long(71-keep[i]));
                require(distance2(p.pos,positions[(keep[i]*7+seed)%9])==0);
                // A prefix skipped by remove_if need not touch its expired smart handle.
                if((seed+5*keep[i])%12!=1 || first+i>=firstHit) comparePoint(p,keep[i],seed);
            }
            ++scenarios;found+=firstHit!=first+n;retained+=count;
        }
    }
    std::printf("%u ranges, %u hits, %u retained, %u checks\n00807c30_TEST PASS\n",scenarios,found,retained,checks);
    return 0;
}
