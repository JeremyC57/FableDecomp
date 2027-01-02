// Behaviour test of 0x009C7EF0, NGameText::CDataBank::ConvertNarratorNameToIndex(const CCharString&) const, run on the row's own object.
// Expected from the code of Fable.exe: the index of the first name in the array at +0x204 (first) / +0x208 (last) that is the same string data, or data of the same length for which
// Compare 0x00411570 gives 0; else -1. A name without data is equal only to one without data. Nothing is written.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
#pragma pack(push, 1)
struct Data { const char* Text; unsigned long Length; unsigned long Rest; unsigned char Flags; long References; };
#pragma pack(pop)
struct Name { const Data* Value; }; struct Bank { unsigned char Before[0x204]; Name* First; Name* Last; Name* End; };
static int g_fails; static jmp_buf g_before, g_after;
extern "C" long __fastcall Function(const Bank* self, int, const Name* name);
#pragma comment(linker, "/alternatename:@Function@12=?ConvertNarratorNameToIndex@CDataBank@NGameText@@QBEJABVCCharString@@@Z")
int main()
{
    static const Data data[9] = { { "HERO", 4 }, { "GUARD", 5 }, { "TRADER", 6 }, { "HERO", 4 }, { "HERA", 4 }, { "", 0 }, { "TRADES", 6 }, { "hero", 4 }, { "HERO", 9 } };   // the last one: the same text with another length
    static const int order[9] = { 1, -1, 4, 0, 3, 6, 2, -1, 1 }; static Name names[9]; static Bank bank, was;   // -1: a name without data
    for (int i = 0; i < 9; ++i) names[i].Value = order[i] < 0 ? 0 : &data[order[i]];
    for (int count = 0; count <= 9; ++count) for (int which = -1; which < 9; ++which) for (int other = 0; other < 2; ++other) {
        static Data copy; if (which >= 0) copy = data[which]; Name name = { which < 0 ? 0 : other ? &copy : &data[which] }; long want = -1, result;   // the same data, or other data with the same text
        for (int k = count - 1; k >= 0; --k) if (which < 0 || order[k] < 0 ? which == order[k] : data[which].Length == data[order[k]].Length && !strcmp(data[which].Text, data[order[k]].Text)) want = k;
        memset(&bank, 0x11, sizeof bank); bank.First = names; bank.Last = names + count; was = bank;
        setjmp(g_before); result = Function(&bank, 0, &name); setjmp(g_after);
        if (result != want || memcmp(&bank, &was, sizeof bank) || memcmp(g_before, g_after, 20)) { ++g_fails; printf("%d names, name %d: %ld, expected %ld\n", count, which, result, want); }
    }
    printf(g_fails ? "009c7ef0_TEST FAIL\n" : "009c7ef0_TEST PASS\n"); return g_fails ? 1 : 0;
}
