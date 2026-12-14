#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_PHYSICS_HELPER_POSITION_PASS33
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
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
#include "engine/fable_script_text.h"

#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#include "engine/CPhysicsMeshObject.h"
#endif

namespace {
struct StringData {char* text; unsigned length,reserved;};
static char tags[10][24],nums[10][8];
static StringData names[20];
static unsigned numbers, concatenations, drops;
static void initialiseNames(){
    for(unsigned i=0;i<10;++i){
        sprintf(tags[i],"NAV_LAYER_0%u",i);
        sprintf(nums[i],"%u",i);
        names[i].text=tags[i];
        names[i].length=strlen(tags[i]);
        names[i+10].text=nums[i];
        names[i+10].length=1;
    }
}
static const StringData* data(const CCharString& s){
    const StringData* result;
    memcpy(&result,&s,4);
    return result;
}
}
inline CCharString::CCharString(const char* text,long n):PStringData(0){
    assert(n==-1);
    for(unsigned j=0;j<20;++j)if(text==names[j].text){
        PStringData=reinterpret_cast<CCharStringData*>(names+j);
        return;
    }
    assert(false);
}
inline CCharString::~CCharString(){++drops;}
#ifndef FABLE_TEST_REAL_POINTERS
inline bool CCharString::FastCompare(const CCharString& other) const{
    return strcmp(data(*this)->text,data(other)->text)<0;
}
#endif
inline CCharString FABLE_FASTCALL GFIntToCharString(long n){
    assert(n>0 && n<=9);
    ++numbers;
    return CCharString(nums[n]);
}
inline CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& suffix){
    assert(!strcmp(prefix,"NAV_LAYER_0"));
    unsigned n=atoi(data(suffix)->text);
    assert(n>0 && n<=9);
    ++concatenations;
    return CCharString(tags[n]);
}

struct Entry {const StringData* key; float x,y,z; long bone;};
static void put(unsigned* image,void* p){memcpy(image,&p,4);}
int main(){
    initialiseNames();
    {
        CCharString key="NAV_LAYER_0"+GFIntToCharString(1);
        assert(!key.FastCompare(key));
    }
    for(unsigned trial=0;trial<4096;++trial){
        Entry entries[27];
        unsigned n=0;
        long marker=1+trial%9;
        long selected=0;
        unsigned wanted=0;
        for(long j=1;j<=9;++j){
            unsigned count=1+(trial+7*j+(trial>>4))%3;
            if(marker==j){
                selected=(trial/9)%count;
                wanted=n+selected;
            }
            for(unsigned t=0;t<count;++t){
                Entry& e=entries[n];
                e.key=names+j;
                e.x=float(n+1);e.y=float(trial+2);e.z=-float(j+4*t);e.bone=long(j);
                ++n;
            }
        }
        unsigned image[48]={0};
        put(image+4,entries);put(image+5,entries+n);put(image+6,entries+27);
        const CPhysicsMesh* m=reinterpret_cast<const CPhysicsMesh*>(image);
        CCharString key(tags[marker]);
        const Entry& expected=entries[wanted];
        C3DVector value=m->GetHelperPointPositionStatic(key,selected);
        assert(value.X==expected.x && value.Y==expected.y && value.Z==expected.z);
#ifdef FABLE_TEST_REAL_POINTERS
        unsigned object[16]={0};
        put(object+1,image);
        float matrix[12]={2,0,0,0,-3,0,0,0,4,5,6,7};
        memcpy(object+2,matrix,sizeof(matrix));
        const CPhysicsMeshObject* placed=reinterpret_cast<const CPhysicsMeshObject*>(object);
        C3DVector point=placed->GetHelperPointPositionStatic(key,selected);
        assert(point.X==2*value.X+5 && point.Y==-3*value.Y+6 && point.Z==4*value.Z+7);
#endif
    }
    puts("00a6c9c0_TEST PASS 4096 indexed helper points");
    return 0;
}
