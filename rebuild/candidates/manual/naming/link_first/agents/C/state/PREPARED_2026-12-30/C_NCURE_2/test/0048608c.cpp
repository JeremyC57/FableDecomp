// Behaviour test for 0x0048608C std::vector<CDateAndTime>::_M_fill_insert, linked with the row's object: count copies of a time (28 bytes) are put before a place, compared with a plain model
// for every place, count and room; without room the work goes to _M_insert_overflow with the place, the time, the count and false.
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
struct STime { long Part[7]; };
static STime g_items[18], g_model[18]; static STime* g_vector[3];
extern "C" void __fastcall Overflow(void* vector, int, STime* at, const STime* time, const void*, unsigned int n, bool atEnd)
{
    Word(vector == g_vector ? "overflow at " : "overflow? at "); Number(at - g_items); Word(" part "); Number(time->Part[6]); Word(" count "); Number(n); Word(atEnd ? " end?; " : "; ");
}
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@IAEXPAVCDateAndTime@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
extern "C" void __fastcall FillInsert(void* vector, int, STime* at, unsigned int n, const STime* time);
#pragma comment(linker, "/alternatename:@FillInsert@20=?_M_fill_insert@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEXPAVCDateAndTime@@IABV3@@Z")

int main()
{
    for (int held = 0; held <= 6; ++held) for (int place = 0; place <= held; ++place) for (int n = 0; n <= 6; ++n) for (int room = 0; room < 3; ++room) {
        int places = room == 0 ? held + n : room == 1 ? 15 : held + n - 1; if (places < held || n == 0 && room == 2) continue;
        memset(g_items, 0x5a, sizeof g_items); int i, p;
        for (i = 0; i < held; ++i) for (p = 0; p < 7; ++p) g_items[i].Part[p] = 100 * i + p;
        STime added; for (p = 0; p < 7; ++p) added.Part[p] = 9900 + p;
        g_vector[0] = g_items; g_vector[1] = g_items + held; g_vector[2] = g_items + places; g_words[0] = 0; memcpy(g_model, g_items, sizeof g_items);
        const STime* from = held > 2 ? g_items + 1 : &added; STime value = *from; bool moved = places < held + n;                           // also a time of the vector itself
        if (!moved) { for (i = held - 1; i >= place; --i) g_model[i + n] = g_model[i]; for (i = 0; i < n; ++i) g_model[place + i] = value; }
        Dirty(); FillInsert(g_vector, 0, g_items + place, n, from);
        CHECK(memcmp(g_model, g_items, sizeof g_items) == 0 && g_vector[0] == g_items && g_vector[1] == g_items + held + (moved ? 0 : n) && g_vector[2] == g_items + places);
        char want[80]; sprintf(want, "overflow at %d part %ld count %d; ", place, value.Part[6], n); CHECK(strcmp(g_words, moved ? want : "") == 0);
    }
    puts("0048608c_TEST PASS");
    return 0;
}
