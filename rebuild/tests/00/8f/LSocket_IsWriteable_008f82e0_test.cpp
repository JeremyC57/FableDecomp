// Behaviour test for 0x008F82E0: LSocket::IsWriteable(milliseconds) -- asks select whether this one socket can be written
// Every answer of select and of the set, the waiting time (50 microseconds for none, a thousand per millisecond otherwise), and the set with the socket alone in it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* socket, void* edx, long milliseconds);
#pragma comment(linker, "/alternatename:@Function@12=?IsWriteable@LSocket@LHNetworkLib@@AAE_NJ@Z")
static char g_socket[0x40]; static long g_milliseconds; static int g_select, g_isSet; static const void* g_set;
extern "C" int __stdcall Select(int count, void* readable, const unsigned int* writeable, void* failed, const long* time)
{
    Log("select"); CHECK(count == 0 && !readable && !failed && writeable[0] == 1 && writeable[1] == 0x1234 && time[0] == 0 && time[1] == (g_milliseconds ? g_milliseconds * 1000 : 50)); g_set = writeable; return g_select;
}
extern "C" { void* g_selectImport = (void*)Select; }
extern "C" int __stdcall IsSet(unsigned int socket, const void* set) { Log("isset"); CHECK(socket == 0x1234 && set == g_set); return g_isSet; }
#pragma comment(linker, "/alternatename:__imp__select@20=_g_selectImport")
#pragma comment(linker, "/alternatename:___WSAFDIsSet@8=_IsSet@8")
int main()
{
    static const long times[] = { 0, 1, 25, -3, 60000 }; memset(g_socket, 0x5A, sizeof g_socket); At<unsigned int>(g_socket, 0x38) = 0x1234; char was[sizeof g_socket]; memcpy(was, g_socket, sizeof was);
    for (int t = 0; t < 5; ++t) for (g_select = -1; g_select < 4; ++g_select) for (g_isSet = 0; g_isSet < 3; ++g_isSet) {
        g_milliseconds = times[t]; CHECK(Function(g_socket, 0, times[t]) == (g_select == 1 && g_isSet)); EXPECT(g_select == 1 ? "select isset " : "select ");
    }
    CHECK(!memcmp(was, g_socket, sizeof was));
    printf(g_fails ? "008f82e0_TEST FAIL\n" : "008f82e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
