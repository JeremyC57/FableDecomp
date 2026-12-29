// Behaviour test of 0x008F8CC0, run on the object of the row: a stream socket whose address may be used again is bound to the resolved address and listens; the first step that fails ends it
#define ROW "008f8cc0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static int g_fail; static long g_ip, g_name[2];
class LHNetworkLib;
namespace std { template <class> class char_traits; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class> class basic_string; }
namespace std { struct __false_type; }
class LHNetworkLib { public: class LSocket; public: struct LAddress;  friend int __cdecl ::main(); };
class LHNetworkLib::LSocket { public: bool Listen(LHNetworkLib::LAddress & a0); public: static bool __fastcall ResolveHost(LHNetworkLib::LAddress & a0, unsigned long & a1);  friend int __cdecl ::main(); };
namespace std { template<> class char_traits<char> { }; }
namespace std { template<> class basic_string<char, std::char_traits<char>, std::allocator<char> > { private: template <class A0> std::basic_string<char, std::char_traits<char>, std::allocator<char> > & _M_assign_dispatch(char * a0, char * a1, std::__false_type const & a2); public: basic_string(char const * a0, std::allocator<char> const & a1);  public: long V[3]; friend int __cdecl ::main(); }; }
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > & std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_M_assign_dispatch<char *>(char * a0, char * a1, std::__false_type const & a2) { Did('a', (long)this, (long)a0, (long)a1); return *this; }
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(char const * a0, std::allocator<char> const & a1) { Did('S'); CHECK(!strcmp(a0, "Winsock Error: ")); V[0] = (long)malloc(16); }
bool __fastcall LHNetworkLib::LSocket::ResolveHost(LHNetworkLib::LAddress & a0, unsigned long & a1) { Did('r', (long)&a0); a1 = g_ip; return true; }
struct sockaddr_in;
extern "C" unsigned int __stdcall socket(int family, int type, int protocol) { Did('s', family, type, protocol); return 0x51; }
extern "C" int __stdcall setsockopt(unsigned int s, int level, int name, const char* value, int length) { Did('o', s, level << 8 | name, *value, length); return g_fail == 1; }
extern "C" unsigned short __stdcall htons(unsigned short value) { Did('h', value); return 0x5678; }
extern "C" int __stdcall bind(unsigned int s, const sockaddr_in* name, int length) { memcpy(g_name, name, 8); Did('b', s, length); return g_fail == 2 ? -1 : 0; }
extern "C" int __stdcall listen(unsigned int s, int backlog) { Did('l', s, backlog); return g_fail == 3 ? -1 : 0; }
extern "C" int __stdcall WSAGetLastError() { Did('e'); return 10048; }
int main()
{
    static long m[0xa0 / 4], a[7]; LHNetworkLib::LSocket* p = (LHNetworkLib::LSocket*)m; LHNetworkLib::LAddress& address = *(LHNetworkLib::LAddress*)a; const long self = (long)m; a[0] = 0x11; a[1] = 0x22; a[3] = 0x33; a[4] = 0x99991234; a[5] = 0x55; a[6] = 0x66;
    for (g_fail = 0; g_fail < 4; ++g_fail) for (g_ip = -1; g_ip <= 0x0a0b0c0d; g_ip += 0x0a0b0c0e) {
        memset(m, 0, sizeof m); bool ok = p->Listen(address); CHECK(ok == (g_fail == 0) && m[0x38 / 4] == 0x51);
        WAS 's', 2, 1, 0); WAS 'o', 0x51, 0xffff << 8 | 4, 1, 1); if (g_fail == 1) { WAS 'e'); END; CHECK(!m[0x4c / 4] && !m[0x28 / 4]); continue; }
        long port = g_ip == -1 ? 0 : 0x5678; WAS 'r', (long)a); if (port) WAS 'h', 0x1234); WAS 'a', self + 0x1c, 0x11, 0x22); WAS 'b', 0x51, 16); CHECK(g_name[0] == (2 | port << 16) && g_name[1] == g_ip && m[0x4c / 4] == g_name[0] && m[0x50 / 4] == g_ip);
        CHECK(m[0x28 / 4] == 0x33 && m[0x2c / 4] == 0x1234 && m[0x30 / 4] == 0x55 && m[0x34 / 4] == 0x66); if (g_fail == 2) { WAS 'e'); END; continue; }
        WAS 'l', 0x51, 0x7fffffff); if (g_fail == 3) { WAS 'S'); WAS 'e'); } END; CHECK(m[0x60 / 4] == (g_fail ? 0 : 1) && m[0x5c / 4] == (g_fail ? 0 : 1));
    }
    ((char*)a)[0] = 0; a[1] = 0; g_fail = 0; g_ip = 1; memcpy((char*)m + 0x1c, a, sizeof a); CHECK(p->Listen(*(LHNetworkLib::LAddress*)((char*)m + 0x1c))); g_read = 4; WAS 'b', 0x51, 16); WAS 'l', 0x51, 0x7fffffff); END;   // its own address is not copied onto itself
    if (g_bad) { printf("008f8cc0 FAIL\n"); return 1; }
    printf("008f8cc0_TEST PASS\n");
    return 0;
}
