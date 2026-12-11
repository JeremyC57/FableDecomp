#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?OnCreate@CTCNamedUserActionPoints@@UAEXXZ
// Inline-budget: the retail CCharString overflow owner at 00433530 expands its three non-POD loops.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
#define FABLE_RETAIL_NAMED_ACTION_POINTS_CREATE_PASS32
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

#include "fable_assert.h"

#else
#include "007ff2f0.cpp"
#endif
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

static const char* labels[] = {"", "ACTION_POINT", "left", "left", "ROOT", "ACTION_POINT_RIGHT", "unrelated"};
static const char* contents(const CCharString& value) {
    void* block=*reinterpret_cast<void* const*>(&value);
    return *reinterpret_cast<const char**>(block);
}
int main() {
    typedef std::vector<long> IndexVector;
    typedef std::vector<CCharString> Names;
    typedef CIntelligentPointer<CThing> ThingHandle;
    const char* sequence[40];
    component[1]=reinterpret_cast<unsigned long>(parentThing);
    parentThing[0x64/4]=reinterpret_cast<unsigned long>(appearance);
    for (int seed=0;seed<9;++seed) {
        for (int count=0;count<=40;++count) {
            IndexVector* freePoints=new(component+0x0c/4) IndexVector();
            IndexVector* blocked=new(component+0x18/4) IndexVector();
            ThingHandle* handle=new(component+0x2c/4) ThingHandle(0);
            Names* names=new(component+0x34/4) Names();
            for (int i=0;i<seed;++i) {
                freePoints->push_back(100+i);
                blocked->push_back(200+i);
                CCharString original("preserved",-1);
                names->push_back(original);
            }
            for (int i=0;i<count;++i) sequence[i]=labels[(seed+i*i+i/3)%7];
            input=sequence; inputCount=count;
            component[0x24/4]=97; component[0x28/4]=102;
            handle->SetPItem(reinterpret_cast<CBaseObject*>(parentThing));
            queries=pointerSets=0;
            int starts=temporaryStarts, ends=temporaryEnds;
            reinterpret_cast<CTCNamedUserActionPoints*>(component)->CTCNamedUserActionPoints::OnCreate();
            assert(queries==1 && pointerSets==1 && temporaryStarts==starts+1 && temporaryEnds==ends+1);
            assert(handle->GetPItem()==0 && blocked->begin()==blocked->end());
            assert(component[0x24/4]==static_cast<unsigned long>(count) && component[0x28/4]==0);
            assert(freePoints->size()==static_cast<unsigned>(count) && names->size()==static_cast<unsigned>(count+seed));
            for (int i=0;i<seed;++i) assert(!strcmp(contents(names->begin()[i]),"preserved"));
            for (int i=0;i<count;++i) {
                assert(freePoints->begin()[i]==i);
                assert(!strcmp(contents(names->begin()[i+seed]),sequence[i]));
            }
            names->~Names(); handle->~ThingHandle(); blocked->~IndexVector(); freePoints->~IndexVector();
            assert(createdText==destroyedText);
        }
    }
    puts("369 cases");
    puts("007ff2f0_TEST PASS");
    return 0;
}
