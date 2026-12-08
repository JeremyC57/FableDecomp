// Behaviour test for 0x0052AD00 CThingMarker::Alloc (host model: the row's body over a stub thing hierarchy; the allocator and the
// physical-base constructor are scripted stubs)
#include <cstdio>
#include <cstdlib>
#include <cstring>

static int g_fail = 0;
static void Check(bool ok, int line) { if (!ok) { g_fail = 1; std::printf("check failed at line %d\n", line); } }
#define CHECK(c) Check((c) ? true : false, __LINE__)

static int g_physicalCtorType = -1;
static bool g_refuse = false;
static bool g_newFlag = true;
static unsigned int g_newSize = 0;
class CClass { public: virtual ~CClass() { } virtual int Id() const { return 0; } };
struct CBaseIntelligentPointer {
    void* m_pItem;
    CBaseIntelligentPointer() : m_pItem(0) { }                  // stub for 0x00A01B10
    virtual ~CBaseIntelligentPointer() { }
};
struct CThingPointer : CBaseIntelligentPointer { };
class CThing : public CClass {
public:
    static void* operator new(size_t size, bool flag) throw()   // stub for 0x004C7380: null when refused
    {
        g_newSize = (unsigned int)size; g_newFlag = flag;
        if (g_refuse) return 0;
        void* p = std::malloc(size); std::memset(p, 0xCD, size); return p;
    }
    static void operator delete(void* p, bool) { std::free(p); }
    static void operator delete(void* p) { std::free(p); }
};
class CThingPhysical : public CThing {
public:
    unsigned long Type;
    CThingPhysical(unsigned long type) : Type(type) { g_physicalCtorType = (int)type; }   // stub for 0x005296B0
};
class CThingGameObject : public CThingPhysical {
public:
    CThingPointer PThingStandingOn;
    CThingGameObject(unsigned long type) : CThingPhysical(type) { }
};
class CThingMarker : public CThingGameObject {
public:
    static long StatGetType() { return 11; }
    virtual int Id() const { return 11; }
    CThingMarker() : CThingGameObject(StatGetType()) { }
    static CClass* Alloc();
};
// the row's body
CClass* CThingMarker::Alloc()
{
    return new (false) CThingMarker;
}

int main()
{
    CClass* c = CThingMarker::Alloc();
    CThingMarker* m = (CThingMarker*)c;
    CHECK(c != 0 && c->Id() == 11 && g_physicalCtorType == 11 && !g_newFlag && g_newSize == sizeof(CThingMarker));
    CHECK(m->PThingStandingOn.m_pItem == 0 && m->Type == 11);
    delete m;
    g_refuse = true; g_physicalCtorType = -1;
    CHECK(CThingMarker::Alloc() == 0 && g_physicalCtorType == -1);
    if (g_fail) { std::printf("0052ad00_TEST FAIL\n"); return 1; }
    std::printf("0052ad00_TEST PASS\n");
    return 0;
}