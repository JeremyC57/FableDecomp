// Behaviour test of 0x00C71CF0: links with the row's object, the callees are supplied here.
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
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
struct _GUID { unsigned long a; unsigned short b, c; unsigned char d[8]; };
extern const _GUID SAL_EAX30_ListenerProperties; const _GUID SAL_EAX30_ListenerProperties = { 1, 2, 3, { 4 } };
typedef int (__cdecl* EAXSETFN)(const _GUID*, unsigned int, unsigned int, void*, unsigned int);
class CSalOpenAL { public: void* ALGetProcAddress(unsigned char* name); unsigned char m_raw[0xf0]; EAXSETFN m_pEAXSet; unsigned char m_rest[0x200]; };
CSalOpenAL g_OpenAL;
static int g_sets = 0; static int g_resolved = 0;
static int __cdecl Set(const _GUID* guid, unsigned int property, unsigned int source, void* value, unsigned int size)
{
    CHECK(guid == &SAL_EAX30_ListenerProperties && property == 5 && source == 0 && size == 4 && *(int*)value == -10000);   // the room level of the listener
    ++g_sets;
    return 0;
}
void* CSalOpenAL::ALGetProcAddress(unsigned char* name) { CHECK(this == &g_OpenAL && strcmp((char*)name, "EAXSet") == 0); ++g_resolved; return (void*)Set; }
static void* g_base = 0;
CSalBaseReverb::CSalBaseReverb() { }
CSalBaseReverb::~CSalBaseReverb() { CHECK(g_sets == 1 && *Raw(this, 4) == 0); g_base = this; }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double block[0x220 / 8];
    memset(block, 0xAB, sizeof(block));
    ((CSalOpenALReverb*)block)->CSalOpenALReverb::~CSalOpenALReverb();
    CHECK(g_base == (void*)block && g_resolved == 1 && *Raw(block, 5) == 0xAB);
    if (g_fail) return 1;
    printf("00c71cf0_TEST PASS\n");
    return 0;
}
