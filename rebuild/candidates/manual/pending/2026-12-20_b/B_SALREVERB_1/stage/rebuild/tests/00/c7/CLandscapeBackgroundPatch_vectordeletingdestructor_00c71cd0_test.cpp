// Behaviour test of 0x00C71CD0: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalPlatform; class CCodaEnvironment;
class CSalReverb {                                       // the slots of the class table in retail order
public:
    virtual ~CSalReverb() { }
    virtual int Create(CSalPlatform*) { return 1; }
    virtual void Release() { }
    virtual bool IsSoftware() const;
    virtual void AddSwInput(const int*);
    virtual void Update(const CCodaEnvironment*) { }
    virtual void Process() { }
};
bool CSalReverb::IsSoftware() const { return false; }
void CSalReverb::AddSwInput(const int*) { }
class CSalBaseReverb : public CSalReverb { public: CSalBaseReverb(); virtual ~CSalBaseReverb(); virtual void GetFrame(short*) { } };
class CSalOpenALReverb : public CSalBaseReverb {
public:
    CSalOpenALReverb();
    virtual ~CSalOpenALReverb();
    virtual int Create(CSalPlatform*);
    virtual void Release();
    virtual void Update(const CCodaEnvironment*);
    virtual void Process();
    virtual void GetFrame(short*);
};
int CSalOpenALReverb::Create(CSalPlatform*) { return 11; }
void CSalOpenALReverb::Update(const CCodaEnvironment*) { }
void CSalOpenALReverb::Process() { }
void CSalOpenALReverb::GetFrame(short* p) { p[0] = 7; }
void CSalOpenALReverb::Release() { }
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static void* g_base = 0; static void* g_destroyed = 0; static void* g_freed = 0;
CSalBaseReverb::CSalBaseReverb() { g_base = this; }
CSalBaseReverb::~CSalBaseReverb() { }
CSalOpenALReverb::~CSalOpenALReverb() { g_destroyed = this; }
extern "C" void __cdecl CodaFree(void* p) { g_freed = p; }
int main()
{
    static double block[0x220 / 8]; short frame = 0;
    memset(block, 0xAB, sizeof(block));
    CSalOpenALReverb* p = ::new (Raw(block, 0)) CSalOpenALReverb;
    CHECK(p == (void*)block && g_base == (void*)block);
    for (int i = 4; i < 0x220; ++i) CHECK(*Raw(block, i) == 0xAB);
    CSalBaseReverb* r = p;
    r->GetFrame(&frame);
    CHECK(r->Create(0) == 11 && frame == 7 && !r->IsSoftware());                // the class table is the derived one
    delete r;                                                                   // slot 0: the destructor, then CodaFree
    CHECK(g_destroyed == (void*)block && g_freed == (void*)block);
    if (g_fail) return 1;
    printf("CLandscapeBackgroundPatch_00c71cd0_TEST PASS\n");
    return 0;
}
