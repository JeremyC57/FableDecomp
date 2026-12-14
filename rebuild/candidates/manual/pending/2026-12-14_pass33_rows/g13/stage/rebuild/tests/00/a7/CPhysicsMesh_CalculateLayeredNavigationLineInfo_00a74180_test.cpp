#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_NAV_CALLER
#define FABLE_RETAIL_NAVIGATION_LINE_CALLER_PASS33
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_PHYSICS_MESH_BASELINE_PASS30
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#ifdef _MSC_VER
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#endif
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"

namespace {
typedef void (CPhysicsMesh::*Builder)();
Builder runNavigation;
template<Builder fn> struct BuilderAccess {
    BuilderAccess() { runNavigation=fn; }
    static BuilderAccess instance;
};
template<Builder fn> BuilderAccess<fn> BuilderAccess<fn>::instance;
template struct BuilderAccess<&CPhysicsMesh::CalculateLayeredNavigationLineInfo>;
#ifdef FABLE_TEST_WITH_NAV_CALLER
Builder runCaller;
template<Builder fn> struct CallerAccess {
    CallerAccess() { runCaller=fn; }
    static CallerAccess instance;
};
template<Builder fn> CallerAccess<fn> CallerAccess<fn>::instance;
template struct CallerAccess<&CPhysicsMesh::CalculateNavigationLineInfo>;
#endif
typedef unsigned char U8;
struct Block { void* first; void* last; void* limit; };
struct PointValue {float x,y,z;};
struct Triangle {unsigned short index[3];};
struct Entry {const char* key;PointValue position;long bone;};
struct Segment {float x,y,x2,y2;};
static unsigned checks, errors, numbers, concatenations, drops, intersections, shrinks, trial;
static U8 mesh[192];static PointValue points[12];static Triangle tris[4];static Entry entries[4];static Block lines[4];
static char tags[6][24],nums[6][8];static bool accept[4];static int expected_face[4];static int calls[4];
static void check_line(bool v,unsigned line){++checks;if(!v){if(errors<8)printf("trial %u line %u\n",trial,line);++errors;}}
#define ck(v) check_line((v),__LINE__)
static void block(void* p,void* s,void* e,void* c){Block* b=(Block*)p;b->first=s;b->last=e;b->limit=c;}

const char* label(const CCharString& s)
{
    const char* text;
    memcpy(&text,&s,sizeof(text));
    return text;
}
}
inline CCharString::CCharString(const char* tag,long length)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(tag)))
{
    ck(length==-1);
}
inline CCharString::~CCharString() { ++drops; }
inline bool CCharString::FastCompare(const CCharString& other) const
{
    return strcmp(label(*this),label(other))<0;
}
inline CCharString FABLE_FASTCALL GFIntToCharString(long n)
{
    ck(n>0 && n<6);
    ++numbers;
    return CCharString(nums[n]);
}
inline CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& suffix)
{
    ck(!strcmp(prefix,"NAV_LAYER_0"));
    int n=atoi(label(suffix));
    ck(n>0 && n<6);
    ++concatenations;
    return CCharString(tags[n]);
}
inline bool CPlane::GetIntersectionWithTriangle(const C3DVector& a,const C3DVector& b,
    const C3DVector& c,C3DVector& first,C3DVector& last) const
{
    const C3DVector* start=reinterpret_cast<const C3DVector*>(points);
    int index=int(&a-start);
    ck(index>=0 && index<12 && index%3==0 && &b==&a+1 && &c==&a+2);
    ck(Normal.Z==1.0f);
    unsigned face=index/3;
    ++intersections;
    ++calls[face];
    if (!accept[face]) return false;
    first=C3DVector(float(face),trial+2.5f,0);
    last=C3DVector(face+0.5f,trial-3.5f,0);
    return true;
}
template<> inline void CArray<C2DLineF>::DeallocateUnusedMemory()
{
    ck(reinterpret_cast<Block*>(this)>=lines && reinterpret_cast<Block*>(this)<lines+4);
    ++shrinks;
}
#ifdef FABLE_TEST_WITH_NAV_CALLER
typedef CArray<C2DLineF> NavigationLinesArray;
template C2DLineF* std::vector<C2DLineF>::erase(C2DLineF*, C2DLineF*);
template NavigationLinesArray* std::vector<NavigationLinesArray>::erase(NavigationLinesArray*, NavigationLinesArray*);
long CPhysicsMesh::CalculateNumberOfNavigationLineLevels() const
{
    ck(static_cast<const void*>(this)==mesh);
    return trial%5;
}
#endif
int main(){
 for(unsigned j=0;j<6;++j){sprintf(tags[j],"NAV_LAYER_0%u",j);sprintf(nums[j],"%u",j);}
 // Check each isolated boundary once before invoking the compiled builder.
 {
    CCharString name="NAV_LAYER_0"+GFIntToCharString(1);
    ck(!name.FastCompare(name));
    CPlane plane(C3DVector(0,0,1),0);
    C3DVector a,b;
    C3DVector* test = reinterpret_cast<C3DVector*>(points);
    ck(!plane.GetIntersectionWithTriangle(test[0],test[1],test[2],a,b));
    reinterpret_cast<CArray<C2DLineF>*>(lines)->DeallocateUnusedMemory();
 }
 for(trial=0;trial<2048;++trial){
   unsigned levels=trial%5,faces=(trial/5)%5,nkeys=0;bool marked[4]={0,0,0,0};unsigned expected_hits=0,expected_shrinks=0;
   memset(mesh,0,sizeof(mesh));memset(lines,0,sizeof(lines));numbers=concatenations=drops=intersections=shrinks=0;
   for(unsigned f=0;f<4;++f){accept[f]=((trial>>(f+2))&1)!=0;calls[f]=0;for(unsigned j=0;j<3;++j){tris[f].index[j]=(unsigned short)(3*f+j);points[3*f+j].x=(float)j;points[3*f+j].y=(float)(j*j);points[3*f+j].z=10.0f*f+(j==0?-1.0f:j==1?-0.5f:1.5f);}}
   for(unsigned i=0;i<4;++i){
     expected_face[i]=-1;if(((trial>>(i+1))&1)==0)continue;
     unsigned face=faces?((i+(trial/25)%4)%faces):0;
     entries[nkeys].key=tags[i+1];entries[nkeys].position.z=10.0f*face;entries[nkeys].bone=(long)(i-trial);++nkeys;
     if(i<levels){++expected_shrinks;if(faces){++expected_hits;expected_face[i]=face;if(accept[face])marked[face]=true;}}
   }
   block(mesh+0x10,entries,entries+nkeys,entries+4);block(mesh+0x30,tris,tris+faces,tris+4);block(mesh+0x3c,points,points+3*faces,points+12);block(mesh+0x48,lines,lines+levels,lines+4);
   CPhysicsMesh* physics=reinterpret_cast<CPhysicsMesh*>(mesh);
#ifdef FABLE_TEST_WITH_NAV_CALLER
   if (levels) {
       (physics->*runCaller)();
       ck(mesh[12]!=0);
   } else
#endif
       (physics->*runNavigation)();
   ck(numbers==levels&&concatenations==levels&&drops==2*levels);ck(shrinks==expected_shrinks&&intersections==expected_hits);
   unsigned retained=0;for(unsigned f=0;f<faces;++f)if(!marked[f]){for(unsigned j=0;j<3;++j)ck(tris[retained].index[j]==f*3+j);++retained;}
   ck(((Block*)(mesh+0x30))->first==tris&&((Block*)(mesh+0x30))->last==tris+retained);
   for(unsigned k=0;k<levels;++k){Segment* first=(Segment*)lines[k].first,*last=(Segment*)lines[k].last;bool present=expected_face[k]>=0&&accept[expected_face[k]];
      ck(present?(last==first+1):(last==first));if(present&&last!=first)ck(first->x==float(expected_face[k])&&first->y==trial+2.5f&&first->x2==expected_face[k]+0.5f&&first->y2==trial-3.5f);free(first);}
 }
 printf("00a74180_TEST %s 2048 cases, %u checks, %u errors\n",errors?"FAIL":"PASS",checks,errors);return errors!=0;
}
