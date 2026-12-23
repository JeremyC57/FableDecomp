// Behaviour test of 0x00C53400: links with the row's object, the callees are supplied here.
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
class CHLRvbParams { public: CHLRvbParams(); unsigned char m_raw[0x68]; };
int main()
{
    static unsigned char block[0x68];
    memset(block, 0xAB, sizeof(block));
    CHECK(::new (block) CHLRvbParams == (void*)block && g_step == 0);
    for (int i = 0; i < 0x68; ++i) CHECK(block[i] == 0xAB);                     // an empty constructor: nothing is written
    if (g_fail) return 1;
    printf("00c53400_TEST PASS\n");
    return 0;
}
