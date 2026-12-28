// Behaviour test for 0x008F8440: LSocket::TryToSendDataFromQueue() -- sends what waits in the output queue
// An empty queue, no socket, a socket that cannot be written, a failed and a good send. The queue keeps its bytes: Fable.exe takes an empty range out of it, and so does the function.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* socket);
#pragma comment(linker, "/alternatename:@Function@4=?TryToSendDataFromQueue@LSocket@LHNetworkLib@@AAE_NXZ")
static char g_socket[0x80], g_data[16]; static bool g_writeable; static int g_result, g_size;
extern "C" bool __fastcall IsWriteable(void* socket, void*, long milliseconds) { Log("writeable"); CHECK(socket == g_socket && milliseconds == 0); return g_writeable; }
extern "C" int __stdcall Send(unsigned int socket, const char* data, int size, int flags) { Log("send"); CHECK(socket == 0x1234 && data == g_data && size == g_size && flags == 0); return g_result; }
extern "C" { void* g_sendImport = (void*)Send; }
#pragma comment(linker, "/alternatename:__imp__send@16=_g_sendImport")
#pragma comment(linker, "/alternatename:?IsWriteable@LSocket@LHNetworkLib@@AAE_NJ@Z=@IsWriteable@12")
int main()
{
    for (g_size = 0; g_size <= 16; g_size += 4) for (int open = 0; open < 2; ++open) for (int w = 0; w < 2; ++w) for (g_result = -1; g_result <= g_size; ++g_result) {
        char was[sizeof g_socket], data[16]; for (int i = 0; i < 16; ++i) data[i] = g_data[i] = (char)(i * 3 + 1); memset(g_socket, 0x5A, sizeof g_socket); At<unsigned int>(g_socket, 0x38) = open ? 0x1234 : ~0u;
        At<char*>(g_socket, 0x64) = g_data; At<char*>(g_socket, 0x68) = g_data + g_size; At<char*>(g_socket, 0x6C) = g_data + 16; memcpy(was, g_socket, sizeof was); g_writeable = w != 0; bool asks = g_size && open;
        CHECK(Function(g_socket) == !(asks && w && g_result == -1)); EXPECT(!asks ? "" : w ? "writeable send " : "writeable "); CHECK(!memcmp(was, g_socket, sizeof was) && !memcmp(data, g_data, 16));
    }
    printf(g_fails ? "008f8440_TEST FAIL\n" : "008f8440_TEST PASS\n");
    return g_fails ? 1 : 0;
}
