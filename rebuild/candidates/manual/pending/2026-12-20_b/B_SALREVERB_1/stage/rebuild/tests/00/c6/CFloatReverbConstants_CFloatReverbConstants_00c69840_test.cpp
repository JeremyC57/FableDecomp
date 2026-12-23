// Behaviour test of 0x00C69840: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CReverbFns; class CFloatReverbConstants; class CReverbConstants;
class CReverbDspEngine {
public:
    CReverbDspEngine(); virtual ~CReverbDspEngine(); virtual void Commit(void*, bool); virtual bool Process(void*, bool, void**, unsigned int);
protected:
    bool CreateParameterBuffers(); void DestroyParameterBuffers();
};
class CReverbDspProcessor { public: CReverbDspProcessor(); virtual ~CReverbDspProcessor(); protected: static CReverbFns* m_pDSP; static int m_iDSP_ResourceCount; };
class CFloatDiffuser { public: CFloatDiffuser(); virtual ~CFloatDiffuser(); void Release(); };
class CFloatLongReverb { public: CFloatLongReverb(); };
class CFloatReverbDspEngine {
public:
    virtual void Clear();
protected:
    virtual bool ProcessReverb(void*, bool, void**, unsigned int);
private:
    void CreateComponents(CFloatReverbConstants*, void*, int*);
};
class CFloatReverbConstants { public: CFloatReverbConstants(); unsigned int m_raw[11]; };
// the callees of the other functions of the unit; none of them runs here
CReverbDspEngine::CReverbDspEngine() { }
CReverbDspEngine::~CReverbDspEngine() { }
void CReverbDspEngine::Commit(void*, bool) { }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { return false; }
bool CReverbDspEngine::CreateParameterBuffers() { return false; }
void CReverbDspEngine::DestroyParameterBuffers() { }
CReverbDspProcessor::CReverbDspProcessor() { }
CReverbDspProcessor::~CReverbDspProcessor() { }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
CFloatDiffuser::CFloatDiffuser() { }
CFloatDiffuser::~CFloatDiffuser() { }
void CFloatDiffuser::Release() { }
CFloatLongReverb::CFloatLongReverb() { }
void CFloatReverbDspEngine::Clear() { }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { return false; }
void CFloatReverbDspEngine::CreateComponents(CFloatReverbConstants*, void*, int*) { }
extern "C" void* __cdecl CodaMalloc(unsigned int) { return 0; }
extern "C" void __cdecl CodaFree(void*) { }
inline void* operator new(unsigned int, void* p) { return p; }
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
int main()
{
    static unsigned int block[11]; int i;
    memset(block, 0xAB, sizeof(block));
    CHECK(::new (block) CFloatReverbConstants == (void*)block);
    CHECK(block[0] != 0xABABABABu && block[1] == 2 && block[2] == 48000);
    for (i = 3; i < 7; ++i) CHECK(block[i] == 0);
    for (i = 7; i < 11; ++i) CHECK(block[i] == 0xABABABABu);                    // the four short reverb lengths are not set
    if (g_fail) return 1;
    printf("00c69840_TEST PASS\n");
    return 0;
}
