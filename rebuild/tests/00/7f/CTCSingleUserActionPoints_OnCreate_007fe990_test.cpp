#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
// Leaf: ?OnCreate@CTCSingleUserActionPoints@@UAEXXZ
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECTNAMES
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "stlport/fable_algorithm.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

static unsigned long component[64], parentThing[128], appearance[2];
static int testCase, queries, pointerSets, temporaryStarts, temporaryEnds;
static int createdText, destroyedText;
static const char* const* input;
static int inputCount;

// Each value gets an independently allocated backing string object, so equal
// content also exercises the non-identity path of the original comparison.
CCharString::CCharString(const char* text,long length) {
    assert(length==-1);
    unsigned long* block=static_cast<unsigned long*>(calloc(4,sizeof(unsigned long)));
    block[0]=reinterpret_cast<unsigned long>(text);
    block[1]=static_cast<unsigned long>(strlen(text));
    block[2]=block[1]+1;block[3]=1;
    PStringData=reinterpret_cast<CCharStringData*>(block);
    ++createdText;
}
CCharString::CCharString(const CCharString& source) : PStringData(source.PStringData) {
    if(PStringData) ++reinterpret_cast<unsigned long*>(PStringData)[3];
    ++createdText;
}
CCharString::~CCharString() {
    if(PStringData && !--reinterpret_cast<unsigned long*>(PStringData)[3]) free(PStringData);
    ++destroyedText;
}
extern const CCharString ACTION_POINT("ACTION_POINT",-1);
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++temporaryStarts; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++temporaryEnds; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    if(reinterpret_cast<void*>(this)==static_cast<void*>(component+0x2c/4)) ++pointerSets;
    PData=reinterpret_cast<CBaseObjectPointer*>(p);
}
void NGraphicAppearance::CTCGraphicAppearance::GetAllDummyObjectNames(std::vector<CCharString>& names) const {
    assert(this==reinterpret_cast<const NGraphicAppearance::CTCGraphicAppearance*>(appearance));
    assert(names.begin()==names.end() && queries++==0 && pointerSets==1);
    // The real caller owns the range and frees the buffer; provide a normal
    // externally populated STLport vector, as the mesh-backed API does.
    typedef std::vector<CCharString> NameVector;
    CCharString* data=inputCount?static_cast<CCharString*>(malloc(sizeof(CCharString)*inputCount)):0;
    for(int i=0;i<inputCount;++i)new(data+i) CCharString(input[i],-1);
    CCharString** limits=reinterpret_cast<CCharString**>(&names);
    limits[0]=data;limits[1]=data?data+inputCount:0;limits[2]=limits[1];
}
static const char* mixed[]={"OTHER","ACTION_POINT","ANOTHER","ACTION_POINT","ACTION_POINX","ACTION_POINT","ACTION_POINT","x"};
static const char* miss[]={"NO","ACTION_POINX","ACTION_POINTS",""};
static const char* consecutive[]={"ACTION_POINT","ACTION_POINT","ACTION_POINT"};
int main() {
    typedef std::vector<long> IndexVector;
    IndexVector* freePoints=new(component+0x0c/4) IndexVector();
    IndexVector* blocked=new(component+0x18/4) IndexVector();
    typedef CIntelligentPointer<CThing> ThingHandle;
    ThingHandle* handle=new(component+0x2c/4) ThingHandle(0);
    component[1]=reinterpret_cast<unsigned long>(parentThing);
    parentThing[0x64/4]=reinterpret_cast<unsigned long>(appearance);
    for(testCase=0;testCase<4;++testCase) {
        const int expected[]={0,4,0,3};
        const char* const* inputs[]={0,mixed,miss,consecutive};const int counts[]={0,8,4,3};
        input=inputs[testCase];inputCount=counts[testCase];queries=pointerSets=0;
        freePoints->push_back(99);blocked->push_back(38);
        component[0x24/4]=19;component[0x28/4]=93;
        reinterpret_cast<CBaseIntelligentPointer*>(handle)->SetPItem(reinterpret_cast<CBaseObject*>(parentThing));
        pointerSets=0;
        int starts=temporaryStarts,ends=temporaryEnds,outstanding=createdText-destroyedText;
        reinterpret_cast<CTCSingleUserActionPoints*>(component)->CTCSingleUserActionPoints::OnCreate();
        assert(queries==1 && pointerSets==1 && createdText-destroyedText==outstanding);
        assert(temporaryStarts==starts+1 && temporaryEnds==ends+1 && handle->GetPItem()==0);
        assert(blocked->begin()==blocked->end() && component[0x28/4]==0 && component[0x24/4]==static_cast<unsigned long>(expected[testCase]));
        assert(freePoints->end()-freePoints->begin()==expected[testCase]);
        for(int i=0;i<expected[testCase];++i)assert(freePoints->begin()[i]==i);
    }
    freePoints->~IndexVector();blocked->~IndexVector();handle->~ThingHandle();
    puts("007fe990_TEST PASS");return 0;
}