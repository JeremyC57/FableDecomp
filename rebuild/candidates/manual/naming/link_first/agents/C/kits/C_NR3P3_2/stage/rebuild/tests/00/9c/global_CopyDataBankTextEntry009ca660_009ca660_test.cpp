// Behaviour test for 0x009CA660 std::__copy over NGameText::CDataBankTextEntry, linked with the row object. An entry is a counted pointer (+0) and a
// narrator index (+4); a counted object has its table at +0 (slot 1 deletes) and its count at +4.
#include <stdio.h>

namespace NGameText { class CDataBankTextEntry; }
namespace std {
struct random_access_iterator_tag { };
template <class I, class O, class D> O __fastcall __copy(I first, I last, O result, const random_access_iterator_tag&, D*);
}
typedef NGameText::CDataBankTextEntry CEntry;

struct SObject { void** Table; unsigned long Refs; };
struct SEntry { SObject* Text; long Narrator; };
static int g_deletes = 0, g_wrong = 0; static SObject* g_deleted[4];
static void __fastcall Delete(SObject* self, int) { if (g_deletes < 4) g_deleted[g_deletes] = self; ++g_deletes; if (self->Refs != 0) ++g_wrong; }
static void __fastcall NotThis(SObject*, int, int) { ++g_wrong; }
static void* g_table[3] = { (void*)&NotThis, (void*)&Delete, (void*)&NotThis };

static SEntry* Copy(SEntry* first, SEntry* last, SEntry* result)
{
    return (SEntry*)std::__copy<CEntry*, CEntry*, int>((CEntry*)first, (CEntry*)last, (CEntry*)result, std::random_access_iterator_tag(), (int*)0);
}

int main()
{
    int bad = 0, i;
    SObject o[5]; for (i = 0; i < 5; ++i) { o[i].Table = g_table; o[i].Refs = 1; }
    o[3].Refs = 2;
    SEntry from[5] = { { &o[0], 10 }, { &o[1], -11 }, { 0, 12 }, { &o[2], 13 }, { &o[2], 14 } };
    SEntry to[6] = { { &o[0], 0 }, { &o[3], 0 }, { &o[3], 0 }, { &o[4], 0 }, { 0, 0 }, { 0, 77 } };
    if (Copy(from, from + 5, to) != to + 5) bad |= 1;
    for (i = 0; i < 5; ++i) if (to[i].Text != from[i].Text || to[i].Narrator != 10 + i - (i == 1 ? 22 : 0)) bad |= 2;
    if (o[0].Refs != 1 || o[1].Refs != 2 || o[2].Refs != 3) bad |= 4;                    // the same object: nothing counted; else one reference for each copy
    if (o[3].Refs != 0 || o[4].Refs != 0) bad |= 8;                                      // the old objects are released
    if (g_deletes != 2 || g_deleted[0] != &o[3] || g_deleted[1] != &o[4] || g_wrong) bad |= 16;   // and deleted with the last reference, in order
    if (to[5].Text != 0 || to[5].Narrator != 77) bad |= 32;
    if (Copy(from, from, to + 1) != to + 1 || o[0].Refs != 1 || g_deletes != 2) bad |= 64;       // an empty range
    if (bad) { printf("009ca660_TEST FAIL %d\n", bad); return 1; }
    printf("009ca660_TEST PASS\n");
    return 0;
}
