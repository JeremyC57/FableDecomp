// Behaviour test for 0x009C8660 NGameText::CDataBank::CloseTextAndGroups, linked with the row object. The out-of-line parts of the two erase calls are
// stubs: std::__copy 0x009CA660 / 0x009CA6C0 and std::__destroy_aux 0x009CABC0 / 0x009CAC00.
#include <stdio.h>
#include <string.h>

namespace NGameText {
class CDataBankTextEntry { public: unsigned char Bytes[8]; };
class CDataBankGroupEntry { public: unsigned char Bytes[4]; };
class CDataBank { public: unsigned char Bytes[0x208]; protected: void CloseTextAndGroups(); };
}
using namespace NGameText;
namespace std {
struct random_access_iterator_tag { };
struct __false_type { };
template <class I, class O, class D> O __fastcall __copy(I first, I last, O result, const random_access_iterator_tag&, D*);
template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);
}
struct SCall { int What; const void* First; const void* Last; const void* Result; };
static SCall g_calls[8]; static int g_count = 0, g_wrong = 0, g_kept = 0;
static void Note(int what, const void* first, const void* last, const void* result) { SCall c = { what, first, last, result }; if (g_count < 8) g_calls[g_count] = c; ++g_count; }
namespace std {
template <> CDataBankTextEntry* __fastcall __copy<CDataBankTextEntry*, CDataBankTextEntry*, int>(CDataBankTextEntry* first, CDataBankTextEntry* last, CDataBankTextEntry* result, const random_access_iterator_tag&, int* distance)
{ Note(1, first, last, result); if (distance) ++g_wrong; return result + g_kept; }
template <> CDataBankGroupEntry* __fastcall __copy<CDataBankGroupEntry*, CDataBankGroupEntry*, int>(CDataBankGroupEntry* first, CDataBankGroupEntry* last, CDataBankGroupEntry* result, const random_access_iterator_tag&, int* distance)
{ Note(3, first, last, result); if (distance) ++g_wrong; return result + g_kept; }
template <> void __fastcall __destroy_aux<CDataBankTextEntry*>(CDataBankTextEntry* first, CDataBankTextEntry* last, const __false_type&) { Note(2, first, last, 0); }
template <> void __fastcall __destroy_aux<CDataBankGroupEntry*>(CDataBankGroupEntry* first, CDataBankGroupEntry* last, const __false_type&) { Note(4, first, last, 0); }
}
struct CBank : CDataBank { void Run() { CloseTextAndGroups(); } };
static bool Is(int i, int what, const void* first, const void* last, const void* result)
{ return g_calls[i].What == what && g_calls[i].First == first && g_calls[i].Last == last && g_calls[i].Result == result; }

int main()
{
    static CBank bank; static void* entries[4]; static CDataBankTextEntry texts[3]; static CDataBankGroupEntry groups[2];
    static unsigned char was[0x208]; int bad = 0, i;
    for (g_kept = 0; g_kept < 2; ++g_kept) {                        // what __copy hands back is where the destroyed part begins and the new end
        memset(&bank, 0x5A, sizeof bank); g_count = 0;
        void** at = (void**)(bank.Bytes + 0x1e0);
        at[0] = entries; at[1] = entries + 4; at[2] = entries + 4;
        at[3] = texts;   at[4] = texts + 3;   at[5] = texts + 3;
        at[6] = groups;  at[7] = groups + 2;  at[8] = groups + 2;
        memcpy(was, bank.Bytes, sizeof was);
        bank.Run();
        if (at[1] != entries) bad |= 1;
        if (at[4] != texts + g_kept || at[7] != groups + g_kept) bad |= 2;
        if (g_count != 4 || g_wrong) bad |= 4;
        if (!Is(0, 1, texts + 3, texts + 3, texts) || !Is(1, 2, texts + g_kept, texts + 3, 0)) bad |= 8;
        if (!Is(2, 3, groups + 2, groups + 2, groups) || !Is(3, 4, groups + g_kept, groups + 2, 0)) bad |= 16;
        for (i = 0; i < 0x208; ++i) if ((i < 0x1e4 || i >= 0x1e8) && (i < 0x1f0 || i >= 0x1f4) && (i < 0x1fc || i >= 0x200) && bank.Bytes[i] != was[i]) bad |= 32;
    }
    if (bad) { printf("009c8660_TEST FAIL %d\n", bad); return 1; }
    printf("009c8660_TEST PASS\n");
    return 0;
}
