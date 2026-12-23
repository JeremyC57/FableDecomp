// Behaviour test of 0x00C54780: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalPlatform; class CCodaEnvironment;
class CSalReverb {                                       // the slots of the class table in retail order
public:
    virtual ~CSalReverb() { }
    virtual int Create(CSalPlatform*) { return 1; }
    virtual void Release() { }
    virtual bool IsSoftware() const { return false; }
    virtual void AddSwInput(const int*);
    virtual void Update(const CCodaEnvironment*) { }
    virtual void Process() { }
    virtual void GetFrame(short*) { }
};
void CSalReverb::AddSwInput(const int*) { }
class CSalBaseReverb : public CSalReverb { public: CSalBaseReverb(); virtual ~CSalBaseReverb(); virtual void GetFrame(short*); };
class CFloatReverbEngine { public: CFloatReverbEngine(); ~CFloatReverbEngine(); };
class CSalSwReverb : public CSalBaseReverb {
public:
    CSalSwReverb();
    virtual ~CSalSwReverb();
    virtual int Create(CSalPlatform*);
    virtual void Release();
    virtual bool IsSoftware() const;
    virtual void Update(const CCodaEnvironment*);
    virtual void Process();
};
void CSalBaseReverb::GetFrame(short*) { }
int CSalSwReverb::Create(CSalPlatform*) { return 11; }
void CSalSwReverb::Release() { }
bool CSalSwReverb::IsSoftware() const { return true; }
void CSalSwReverb::Update(const CCodaEnvironment*) { }
void CSalSwReverb::Process() { }
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static int g_step = 0;
static void* g_base = 0; static void* g_engine = 0; static void* g_destroyed = 0; static void* g_freed = 0;
CSalBaseReverb::CSalBaseReverb() { g_base = this; CHECK(++g_step == 1); }
CSalBaseReverb::~CSalBaseReverb() { }
CSalSwReverb::~CSalSwReverb() { g_destroyed = this; }
CFloatReverbEngine::CFloatReverbEngine() { g_engine = this; CHECK(++g_step == 2); }
CFloatReverbEngine::~CFloatReverbEngine() { }
extern "C" void __cdecl CodaFree(void* p) { g_freed = p; }
int main()
{
    static double block[0x900 / 8];
    memset(block, 0xAB, sizeof(block));
    CSalSwReverb* p = ::new (Raw(block, 0)) CSalSwReverb;
    CHECK(p == (void*)block && g_step == 2 && g_base == (void*)block && g_engine == Raw(block, 0x2f8));
    for (int i = 0x220; i < 0x824; ++i) CHECK(*Raw(block, i) == 0xAB);          // no member constructor writes, the one at +0x290 included
    CSalReverb* r = p;
    CHECK(r->IsSoftware() && r->Create(0) == 11);                               // the class table is the derived one
    delete r;                                                                   // slot 0: the destructor, then CodaFree
    CHECK(g_destroyed == (void*)block && g_freed == (void*)block);
    if (g_fail) return 1;
    printf("PASS_00c54780\n");
    return 0;
}
