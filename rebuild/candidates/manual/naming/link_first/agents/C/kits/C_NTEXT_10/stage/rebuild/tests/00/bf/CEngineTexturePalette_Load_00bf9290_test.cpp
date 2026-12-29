// Behaviour test for 0x00BF9290 CEngineTexturePalette::Load: a retail palette clears the list; else the count, the first name with index 0, then names with the index of the bank or the default one, linked with the row object.
#include <cstdio>
#include <cstring>
static int g_ctor = 0, g_dtor = 0;
class CCharString { public: const char* PStringData; CCharString(); CCharString(const CCharString& o) : PStringData(o.PStringData) { ++g_ctor; } ~CCharString(); const CCharString& operator=(const CCharString& o); };
CCharString::CCharString() { ++g_ctor; PStringData = "new"; }                 // stub: 0x0099E4B0
CCharString::~CCharString() { ++g_dtor; PStringData = 0; }                    // stub: 0x0099EAE0
const CCharString& CCharString::operator=(const CCharString& o) { PStringData = o.PStringData; return *this; }   // stub: 0x0099EFB0
class CCharString; class CDataInputStream; class CEngineTexturePalette { public: struct CPaletteEntry; void Load(CDataInputStream& stream); };   // Load: the row
class CBankFile { public: unsigned long FindIndexBySymbol(const CCharString& name) const; };
static int g_find = 0;
unsigned long CBankFile::FindIndexBySymbol(const CCharString& name) const { ++g_find; return strcmp(name.PStringData, "b") == 0 ? 42 : strcmp(name.PStringData, "d") == 0 ? 7 : 0; }   // stub: 0x009CCDC0
class CDataInputStream { public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual CCharString ReadNullTerminatedString();   // slot 6
    unsigned long StreamPos; unsigned long StreamSize; const unsigned char* CurrentSourcePtr; unsigned long SourceChunkStreamPos; long SourceChunkBytesRemaining;
    const char** Names;
private: void ReadWithSrcChunkOverflow(unsigned char* to, long size);
};
void CDataInputStream::V0() { } void CDataInputStream::V1() { } void CDataInputStream::V2() { } void CDataInputStream::V3() { } void CDataInputStream::V4() { } void CDataInputStream::V5() { }
CCharString CDataInputStream::ReadNullTerminatedString() { CCharString s; s.PStringData = *Names++; return s; }
static int g_over = 0;
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* to, long size) { ++g_over; memset(to, 0, size); to[0] = 2; }                                             // stub: 0x00993CA0
struct SEntry { unsigned long Index; const char* Name; };
struct SPalette { void* Bank; SEntry* Start; SEntry* Finish; SEntry* End; unsigned long DefaultIndex; bool RetailVersion; };
typedef CEngineTexturePalette::CPaletteEntry TElem;
namespace std { template <class T> class allocator; template <class T, class A> class vector { public: T* Start; T* Finish; T* End; void resize(unsigned int n); }; }
static SEntry g_store[8]; static int g_resize = 0; static unsigned int g_n = 99;
template <class T, class A> void std::vector<T, A>::resize(unsigned int n) { ++g_resize; g_n = n; Start = (T*)g_store; Finish = (T*)(g_store + n); }                    // stub: 0x00BF97A0
template void std::vector<TElem, std::allocator<TElem> >::resize(unsigned int);

int main()
{
    int bank; SPalette p = { &bank, 0, 0, 0, 5, true }; int i; for (i = 0; i < 8; ++i) { g_store[i].Index = 77; g_store[i].Name = 0; }
    static const char* names[4] = { "a", "b", "c", "d" }; unsigned char data[5] = { 0, 4, 0, 0, 0 };
    CDataInputStream s; s.StreamPos = 0; s.StreamSize = 5; s.CurrentSourcePtr = data; s.SourceChunkStreamPos = 0; s.SourceChunkBytesRemaining = 5; s.Names = names;
    ((CEngineTexturePalette&)p).Load(s);
    bool ok = !p.RetailVersion && g_resize == 1 && g_n == 4 && g_find == 3 && g_ctor == g_dtor && s.StreamPos == 5 && s.SourceChunkBytesRemaining == 0 && g_over == 0 && s.Names == names + 4;
    for (i = 0; i < 4; ++i) ok &= g_store[i].Name == names[i];
    ok &= g_store[0].Index == 0 && g_store[1].Index == 42 && g_store[2].Index == 5 && g_store[3].Index == 7 && g_store[4].Index == 77;
    unsigned char one = 1; s.CurrentSourcePtr = &one; s.SourceChunkBytesRemaining = 1; g_find = 0;
    ((CEngineTexturePalette&)p).Load(s); ok &= p.RetailVersion && g_resize == 2 && g_n == 0 && g_find == 0 && s.StreamPos == 6 && s.Names == names + 4;
    unsigned char no = 0; s.CurrentSourcePtr = &no; s.SourceChunkBytesRemaining = 1; s.Names = names;   // the count lies behind the end of the chunk
    ((CEngineTexturePalette&)p).Load(s); ok &= !p.RetailVersion && g_over == 1 && g_n == 2 && s.Names == names + 2;
    std::printf(ok ? "00bf9290_TEST PASS\n" : "00bf9290_TEST FAIL\n");
    return ok ? 0 : 1;
}
