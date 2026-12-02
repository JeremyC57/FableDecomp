#include <cstdio>
#include <cassert>
#include <cstdlib>
#include <cstring>
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CODA_ENVIRONMENT_FACTORY
#include "engine/CCodaContext.h"
#include "engine/CodaEnvironment.h"

CCodaContext CODA;
int CODA_Error;
static unsigned freeChecks, adds, removals, releases, allocations, creations, callbacks, ctors;
static int initResult, reported;
static bool allocationFails;
static CCodaEnvironment* freeSlot;
static CCodaObject* added;
static CCodaEnvironment* released;
CCodaObjectBase::~CCodaObjectBase() {}
CCodaObject::CCodaObject() : m_pPrev(0), m_pNext(0) { ++ctors; }
CCodaObject::~CCodaObject() {}
CCodaEnvironment::~CCodaEnvironment() {}
extern "C" void* FABLE_CDECL CodaMalloc(unsigned size) {
    ++allocations;
    assert(size == 0x80);
    if (allocationFails) return 0;
    void* obj = std::malloc(size);
    std::memset(obj, 0x37, size);
    return obj;
}
extern "C" void FABLE_CDECL CodaFree(void* ptr) { std::free(ptr); }
CCodaObject* CCodaObjectList::GetFree() const { ++freeChecks; return freeSlot; }
void CCodaObjectList::RemoveFree() { ++removals; }
void CCodaObjectList::Add(CCodaObject* ptr) { ++adds; added = ptr; }
int CCodaEnvironment::Create() {
    ++creations;
    if (allocations) assert(!m_pReverb);
    return initResult;
}
void CCodaContext::ReleaseEnvironment(CCodaEnvironment* env) { ++releases; released = env; }
static void FABLE_STDCALL onError(int code) { ++callbacks; reported = code; }
int main() {
    CCodaEnvironment pooled;
    CCodaContext context;
    assert(sizeof(CCodaEnvironment) == 0x80 && sizeof(CCodaContext) == 0xa8);
    unsigned count = 0;
    for (int capacity = -2; capacity <= 2; ++capacity)
        for (int flags = 0; flags < 64; ++flags) {
            CODA_Error = flags & 1 ? -81 : 0;
            int initialError = CODA_Error;
            initResult = flags & 2 ? -19 : flags & 4 ? 7 : 0;
            freeSlot = flags & 8 ? &pooled : 0;
            allocationFails = (flags & 16) != 0;
            void (FABLE_STDCALL *callback)(int) = flags & 32 ? onError : 0;
            std::memcpy(reinterpret_cast<char*>(&CODA) + 0x7c, &callback, sizeof(callback));
            std::memcpy(reinterpret_cast<char*>(&context) + 0x78, &capacity, sizeof(capacity));
            bool haveObject = capacity > 0 ? freeSlot != 0 : capacity == -1 && !allocationFails;
            int error = capacity == 0 || capacity < -1 ? -9 : haveObject ? initResult : 0;
            freeChecks = adds = removals = releases = allocations = creations = callbacks = ctors = 0;
            released = 0; added = 0; reported = 0;
            CCodaEnvironment* obj = context.CreateEnvironment();
            assert((obj != 0) == (haveObject && !initResult));
            if (capacity > 0 && obj) assert(obj == freeSlot);
            assert(freeChecks == (capacity > 0) && allocations == (capacity == -1));
            assert(ctors == (capacity == -1 && !allocationFails) && creations == haveObject);
            assert(CODA_Error == (initialError ? initialError : error));
            assert(callbacks == (!initialError && error && callback));
            if (callbacks) assert(reported == error);
            assert(adds == haveObject && added == obj);
            assert(removals == (haveObject && capacity > 0));
            assert(releases == (haveObject && initResult != 0));
            if (capacity == -1 && haveObject) delete (obj ? obj : released);
            ++count;
        }
    std::printf("00c3dde0_TEST PASS %u\n", count);
    return 0;
}
