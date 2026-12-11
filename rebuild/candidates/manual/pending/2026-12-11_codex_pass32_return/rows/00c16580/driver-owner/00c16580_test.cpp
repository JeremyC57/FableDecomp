#include <stdio.h>
#include <new>
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"
#include "libpk/CVtable012b2ab0.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c16580.cpp"
#endif

static CVtable012b2ab0* owner;
static CScriptHost* expected;
static void* baseTable;
static int posted;

CVtable012b2ab0::CVtable012b2ab0(void* p) : m_pSource(p), m_pHelper(0) {}
long CVtable012b2ab0::LoadScript(void*, const SParams_00c16310*, const SRecord_00c16310*) { return 0; }
long CVtable012b2ab0::ReleaseScript(CScript*) { return 0; }
class DerivedLoader : public CVtable012b2ab0 {
public:
    DerivedLoader(void* p) : CVtable012b2ab0(p) {}
    virtual long ReleaseScript(CScript*) { return 1; }
};

CScriptHost::CScriptHost(void* owner) : Payload(0), Owner(owner) {}
CScriptHost::~CScriptHost() {}
void CScriptHost::Post() { posted=-10; }
long CScriptHost::GetEventCount() { return 0; }
void* CScriptHost::GetEventByIndex(unsigned long) { return 0; }
void CScriptHost::ClearEvents() {}
long CScriptHost::GetQueuedEvent(long,long*,long*) { return 0; }
bool CScriptHost::TryActivate(void*) { return false; }
class ObservingHost : public CScriptHost {
public:
    ObservingHost() : CScriptHost(0) {}
    virtual void Post() {
        if (this!=expected || owner->m_pHelper!=this || *reinterpret_cast<void**>(owner)!=baseTable) posted=-10;
        else ++posted;
    }
};

int main()
{
    int source=1;
    CVtable012b2ab0 reference(&source);
    baseTable=*reinterpret_cast<void**>(&reference);
    ObservingHost host;
    expected=&host;
    for (int i=0; i<2; ++i) {
        union { double alignment; unsigned char bytes[sizeof(DerivedLoader)]; } storage;
        owner=new (&storage) DerivedLoader(&source);
        if (*reinterpret_cast<void**>(owner)==baseTable) return 1;
        owner->m_pHelper=i ? &host : 0;
        owner->CVtable012b2ab0::~CVtable012b2ab0();
        // Read the released object's representation from the still-live placement storage.
        if (*reinterpret_cast<void**>(storage.bytes+4)!=&source ||
            *reinterpret_cast<void**>(storage.bytes+8)!=0 || posted!=i) return 2;
    }
    puts("00c16580_TEST PASS");
    return 0;
}
