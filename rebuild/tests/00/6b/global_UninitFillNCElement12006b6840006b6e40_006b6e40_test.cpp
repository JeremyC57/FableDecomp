// Behaviour test for 0x006B6E40 std::__uninitialized_fill_n on CEnvironmentThemePriorityStack, linked with the row's object: n copies of the stack stand
// in the raw memory, each with its own block of entries, and the address behind the last one comes back.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
struct __false_type { };
template <class I, class N, class T> I __fastcall __uninitialized_fill_n(I first, N n, const T& value, const __false_type& tag);
}
namespace NEnvironmentInternal { class CEnvironmentThemePriorityStack { public: unsigned char *First, *Last, *End; }; }
typedef NEnvironmentInternal::CEnvironmentThemePriorityStack TStack;
enum { ENTRY = 0x30 };
struct CEntry { float BaseWeight; bool Locked; void* Themes[3]; long Target; float Weight; bool Active; double Start; float Duration; };   // the entry's fields, its list of themes empty
int main()
{
    CHECK(sizeof(CEntry) == ENTRY);
    CEntry entries[3];
    std::memset(entries, 0, sizeof(entries));
    for (int i = 0; i < 3; ++i) {
        entries[i].BaseWeight = 1.5f + i; entries[i].Locked = i == 1; entries[i].Target = 40 + i; entries[i].Weight = 2.5f + i;
        entries[i].Active = i == 2; entries[i].Start = 3.25 + i; entries[i].Duration = 9.0f + i;
    }
    TStack value; value.First = (unsigned char*)entries; value.Last = (unsigned char*)(entries + 2); value.End = (unsigned char*)(entries + 3);
    TStack out[5];
    std::memset(out, 0xAB, sizeof(out));
    std::__false_type tag;
    TStack* r = std::__uninitialized_fill_n((TStack*)&out[1], (unsigned int)3, value, tag);
    CHECK(r == &out[4]);
    CHECK(out[0].First == (unsigned char*)0xABABABAB && out[4].First == (unsigned char*)0xABABABAB && out[0].End == out[0].First && out[4].End == out[4].First);
    for (int k = 1; k < 4 && !g_bad; ++k) {
        CHECK(out[k].First != 0 && out[k].First != value.First && out[k].First != out[k == 1 ? 2 : 1].First);
        CHECK(out[k].Last - out[k].First == 2 * ENTRY && out[k].End == out[k].Last && _msize(out[k].First) == 2 * ENTRY);
        for (int i = 0; i < 2; ++i) {
            const CEntry& e = ((CEntry*)out[k].First)[i];
            CHECK(e.BaseWeight == 1.5f + i && e.Locked == (i == 1) && e.Target == 40 + i && e.Weight == 2.5f + i && !e.Active && e.Start == 3.25 + i && e.Duration == 9.0f + i);
        }
    }
    r = std::__uninitialized_fill_n((TStack*)&out[4], (unsigned int)0, value, tag);
    CHECK(r == &out[4] && out[4].First == (unsigned char*)0xABABABAB);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006b6e40_TEST PASS\n");
    return 0;
}
