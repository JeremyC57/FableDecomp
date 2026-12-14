#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_NAMED_SOURCE_PASS33
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

static unsigned allocated, added, pushed, released;
static bool canAdd, pushOK;
static CTCOpinionSource* component;
static CThing* expectedOwner;
static const CCharString* sourceName;
static const CCharString* componentName;
inline CCharString::CCharString(const char* text, long n) : PStringData(0)
{
    assert(n == -1);
    if (!strcmp(text, "CTCOpinionSource")) {
        ++allocated;
        componentName = this;
    } else {
        assert(!strcmp(text, "OPINION_SOURCE_TRESPASSER"));
        sourceName = this;
    }
}
inline CCharString::~CCharString()
{
    if (componentName == this) {
        ++released;
        componentName = 0;
    }
}
inline CTCBase* CThing::AddTC(const CCharString& type, bool replace, const CTCParamsBase* params)
{
    ++added;
    assert(this == expectedOwner && &type == componentName && !replace && !params);
    return canAdd ? component : 0;
}
inline bool CTCOpinionSource::PushNewSourceDef(const CCharString& name)
{
    ++pushed;
    assert(this == component && &name == sourceName);
    return pushOK;
}
template<class T> static void setField(void* base, unsigned offset, T value)
{
    memcpy(static_cast<unsigned char*>(base)+offset, &value, sizeof(value));
}
int main()
{
    unsigned long storage[128] = {0}, api[128] = {0}, service[128] = {0};
    expectedOwner = reinterpret_cast<CThing*>(storage);
    component = reinterpret_cast<CTCOpinionSource*>(api);
    COpinionReactionManager* manager = reinterpret_cast<COpinionReactionManager*>(service);
    CCharString name("OPINION_SOURCE_TRESPASSER");
    CCharString type("CTCOpinionSource");
    expectedOwner->AddTC(type, false, 0);
    component->PushNewSourceDef(name);
    for (unsigned i=0; i<8192; ++i) {
        bool present = (i&1)!=0, request = (i&2)!=0;
        canAdd = (i&4)!=0;
        pushOK = (i&8)!=0;
        std::pair<ETCInterfaceType,CTCBase*> entries[3];
        entries[0].first = static_cast<ETCInterfaceType>(i%79);
        entries[1].first = TCI_OPINION_SOURCE;
        entries[1].second = component;
        entries[2].first = static_cast<ETCInterfaceType>(81 + i%90);
        setField(storage, 0x28, present ? 1UL<<16 : 0UL);
        setField(storage, 0x44, entries + (i/16)%2);
        setField(storage, 0x48, entries + 2 + (i/32)%2);
        CTCOpinionSource* result = reinterpret_cast<CTCOpinionSource*>(service);
        allocated = released = added = pushed = 0;
        const bool ok = manager->AttachOpinionSource(*expectedOwner, name, request ? &result : 0);
        assert(ok == ((present || canAdd) && pushOK));
        assert(allocated == unsigned(!present) && released == allocated && added == allocated);
        assert(pushed == unsigned(present || canAdd));
        if (request)
            assert(result == (present || canAdd ? component : 0));
    }
    puts("8192 existing and added opinion-source cases\n00700780_TEST PASS");
}
