// Behaviour test of 0x00C6AD90: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalPlatform; class CCodaEnvironment;
class CSalReverb {                                       // the slots of the class table in retail order; both constructors come from the row's unit
public:
    CSalReverb();
    virtual ~CSalReverb();
    virtual int Create(CSalPlatform*);
    virtual void Release();
    virtual bool IsSoftware() const;
    virtual void AddSwInput(const int*);
    virtual void Update(const CCodaEnvironment*) { }
    virtual void Process() { }
};
class CSalBaseReverb : public CSalReverb { public: CSalBaseReverb(); virtual ~CSalBaseReverb(); virtual void GetFrame(short*); };
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static void* g_base = 0; static void* g_root = 0; static void* g_freed = 0;
CSalReverb::~CSalReverb() { g_root = this; }
CSalBaseReverb::~CSalBaseReverb() { g_base = this; }
int CSalReverb::Create(CSalPlatform*) { return 11; }
void CSalReverb::Release() { }
bool CSalReverb::IsSoftware() const { return true; }
void CSalReverb::AddSwInput(const int*) { }
void CSalBaseReverb::GetFrame(short* p) { p[0] = 7; }
extern "C" void __cdecl CodaFree(void* p) { g_freed = p; }
int main()
{
    static double block[0x240 / 8]; short frame = 0;
    for (int shift = 0; shift < 16; shift += 4) {
        unsigned char* at = Raw(block, shift);
        memset(block, 0xAB, sizeof(block));
        CSalBaseReverb* p = ::new (at) CSalBaseReverb;
        unsigned long mix = *(unsigned long*)(at + 0x21c);
        CHECK(p == (void*)at && (mix & 15) == 0 && mix >= (unsigned long)at + 12 && mix < (unsigned long)at + 28);   // the first 16-byte boundary from +0x0C on
        for (int i = 4; i < 0x21c; ++i) CHECK(at[i] == 0xAB);
        p->GetFrame(&frame);
        CHECK(p->Create(0) == 11 && p->IsSoftware() && frame == 7);
    }
    CSalReverb* r = ::new (Raw(block, 0)) CSalBaseReverb;
    delete r;                                                                   // slot 0: the destructor, then CodaFree
    CHECK(g_base == (void*)block && g_freed == (void*)block);
    if (g_fail) return 1;
    printf("CLandscapeBackgroundPatch_00c6ad90_TEST PASS\n");
    return 0;
}
