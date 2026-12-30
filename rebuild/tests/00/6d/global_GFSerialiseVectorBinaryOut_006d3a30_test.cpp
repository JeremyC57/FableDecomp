// Behaviour test of 0x006D3A30, run on the object of the row: the number of the pairs, then the string and the number of each; the texts that the debug build used come and go
#define ROW "006d3a30"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
static const void* g_text[2];
class CDataOutputStream;
class CCharString;
namespace std { template <class, class> struct pair; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CDataOutputStream { public: void WriteSLONG(long a0); public: void WriteNullTerminatedString(CCharString const & a0);  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(CCharString const & a0); public: CCharString(char const * a0, long a1);  public: long v; friend int __cdecl ::main(); };
template <class A0> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream & a0, std::vector<std::pair<CCharString, long>, std::allocator<std::pair<CCharString, long> > > & a1);
void CDataOutputStream::WriteSLONG(long a0) { Did('n', (long)this, a0); }
void CDataOutputStream::WriteNullTerminatedString(CCharString const & a0) { Did('s', (long)this, (long)&a0); }
CCharString::~CCharString() { if (g_text[0] != this && g_text[1] != this) ++g_bad; Did('~'); }
CCharString::CCharString(CCharString const & a0) { if (g_text[0] != &a0) ++g_bad; g_text[1] = this; Did('k'); }
CCharString::CCharString(char const * a0, long a1) { g_text[0] = this; Did('c', *a0, a1); }
int main()
{
    g_read = g_did = 0;
    long v[4][2] = { { 1, 0x101 }, { 2, 0x102 }, { 3, 0x103 }, { 4, 0x104 } }, list[3]; for (int len = 0; len < 4; ++len) {
        list[0] = (long)v; list[1] = (long)(v + len); list[2] = (long)(v + 4); FILL; GFSerialiseVectorBinaryOut<std::pair<CCharString, long> >(*(CDataOutputStream*)0x10, *(std::vector<std::pair<CCharString, long> >*)list);
        WAS 'c', 0, -1); WAS 'k'); WAS '~'); WAS 'n', 0x10, len); for (int i = 0; i < len; ++i) { WAS 's', 0x10, (long)v[i]); WAS 'n', 0x10, 0x101 + i); } WAS '~'); END; }
    if (g_bad) { printf("006d3a30 FAIL\n"); return 1; }
    printf("006d3a30_TEST PASS\n");
    return 0;
}
