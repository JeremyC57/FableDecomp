// Behaviour test for 0x004861DF std::vector<unsigned char>::resize(count), linked with the row's object: a smaller count cuts the end off, a larger one asks for the missing places with the value zero.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static unsigned char g_bytes[16]; static unsigned char* g_room[0x410010];                                            // the vector stands above 0x01000000: no byte of its address is 0
#define g_vector (g_room + 0x410000)
extern "C" void __fastcall Fill(unsigned char** vector, int, unsigned char* at, unsigned int n, const unsigned char* value)
{
    Word(vector == g_vector && at == vector[1] ? "fill " : "fill? "); Number(n); Word(" with "); Number(*value); Word("; "); for (; n; --n) *vector[1]++ = *value;
}
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z=@Fill@20")
extern "C" void* __fastcall CopyBytes(const char* first, const char* last, char* to) { size_t n = last - first; memmove(to, first, n); return to + n; }
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@CopyBytes@12")
extern "C" void __fastcall Resize(void* vector, int, unsigned int n);
#pragma comment(linker, "/alternatename:@Resize@12=?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z")

int main()
{
    memset(g_bytes, 7, sizeof g_bytes); g_vector[0] = g_bytes; g_vector[1] = g_bytes + 5; g_vector[2] = g_bytes + 16;
    Dirty(); Resize(g_vector, 0, 9); CHECK(strcmp(g_words, "fill 4 with 0; ") == 0 && g_vector[1] == g_bytes + 9 && g_bytes[4] == 7 && g_bytes[5] == 0 && g_bytes[8] == 0 && g_bytes[9] == 7);
    g_words[0] = 0; Dirty(); Resize(g_vector, 0, 3); CHECK(!g_words[0] && g_vector[1] == g_bytes + 3);
    Dirty(); Resize(g_vector, 0, 0); CHECK(!g_words[0] && g_vector[1] == g_bytes && g_vector[0] == g_bytes && g_vector[2] == g_bytes + 16);
    puts("004861df_TEST PASS");
    return 0;
}
