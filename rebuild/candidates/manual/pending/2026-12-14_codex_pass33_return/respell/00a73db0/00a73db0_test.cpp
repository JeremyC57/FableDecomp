#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_NAVIGATION_LINE_CALLER_PASS33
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

namespace {
typedef long (CPhysicsMesh::*Counter)() const;
Counter countLevels;
template<Counter fn> struct Access {
    Access(){countLevels=fn;}
    static Access instance;
};
template<Counter fn> Access<fn> Access<fn>::instance;
template struct Access<&CPhysicsMesh::CalculateNumberOfNavigationLineLevels>;
struct Record {const StringData* key; long payload[4];};
}
int main(){
    initialiseNames();
    {
        CCharString s="NAV_LAYER_0"+GFIntToCharString(1);
        assert(!s.FastCompare(s));
    }
    for(unsigned k=0;k<4096;++k){
        Record records[18];
        unsigned n=0;
        long highest=0;
        for(long j=1;j<=9;++j){
            if(k&(1u<<(j-1))){
                records[n++].key=names+j;
                if(k&(1u<<(9+j%3)))records[n++].key=names+j;
                highest=j;
            }
        }
        unsigned image[48]={0};
        Record* bounds[]={records,records+n,records+18};
        memcpy(image+4,bounds,sizeof(bounds));
        numbers=concatenations=drops=0;
        const CPhysicsMesh* physics=reinterpret_cast<const CPhysicsMesh*>(image);
        assert((physics->*countLevels)()==highest);
        assert(numbers==9 && concatenations==9 && drops==18);
    }
    puts("00a73db0_TEST PASS 4096 sparse and repeated marker sets");
    return 0;
}
