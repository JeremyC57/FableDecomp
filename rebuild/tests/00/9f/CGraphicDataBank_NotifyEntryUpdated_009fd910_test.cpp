// Behaviour test for 0x009FD910 CGraphicDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data), run on the object of the row.
// An index inside GraphicList (+0x1E0, 44 bytes an entry) whose Index (+0x24) is not -1: NotifyEntryRemoved(index) (slot 14) first; then, always, NotifyEntryAdded
// (slot 12) with the three arguments unchanged. The function is reached through slot 13.
#include <cstdio>
#include <cstring>

template <class T> class CArray { public: T* First; T* Last; T* End; };
static char g_seq[32]; static int g_bad = 0;
static void Step(const char* s) { if (std::strlen(g_seq) < 24) std::strcat(g_seq, s); }

class CGraphicInfo { public: unsigned char Header[28]; long TextureType; void* Bank; long Index; void* Frames; };
#define WRONG(n) virtual void v##n() { Step("?"); }
static const void* g_bank[2]; static unsigned long g_type = 0, g_index = 0, g_removed = 0; static const void* g_data = 0;
class CGraphicDataBank { public:
    WRONG(0) WRONG(1) WRONG(2) WRONG(3) WRONG(4) WRONG(5) WRONG(6) WRONG(7) WRONG(8) WRONG(9) WRONG(10) WRONG(11)
protected:
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);      // slot 12
    virtual void NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data);    // slot 13, the row
    virtual void NotifyEntryRemoved(unsigned long index);                                                  // slot 14
public:
    WRONG(15) WRONG(16)
    unsigned char Before[0x1DC];
    CArray<CGraphicInfo> GraphicList;                                        // +0x1E0
    void Update(unsigned long t, unsigned long i, const CArray<char>& d) { NotifyEntryUpdated(t, i, d); }
};
void CGraphicDataBank::NotifyEntryAdded(unsigned long t, unsigned long i, const CArray<char>& d) { Step("A"); g_bank[1] = this; g_type = t; g_index = i; g_data = &d; }
void CGraphicDataBank::NotifyEntryRemoved(unsigned long i) { Step("R"); g_bank[0] = this; g_removed = i; }

#define CHECK(c) do { if (!(c)) { std::printf("line %d: %s\n", __LINE__, #c); g_bad = 1; } } while (0)
int main()
{
    static CGraphicDataBank bank; static CGraphicInfo list[8]; static CArray<char> data;
    CHECK(sizeof(CGraphicInfo) == 44 && (char*)&bank.GraphicList - (char*)&bank == 0x1E0);
    // every word of an empty entry but Index looks like a full one, and the other way round
    for (int i = 0; i < 8; ++i) { std::memset(&list[i], i == 1 || i == 4 ? 0 : 0xFF, sizeof(CGraphicInfo)); }
    list[0].Index = 0; list[1].Index = -1; list[2].Index = 2; list[3].Index = -2; list[4].Index = -1; list[5].Index = 5; list[6].Index = 6; list[7].Index = 7;
    bank.GraphicList.First = list; bank.GraphicList.Last = list + 6; bank.GraphicList.End = list + 8;
    struct { unsigned long Type, Index; const char* Steps; } c[] = {
        { 7, 0, "RA" }, { 8, 1, "A" }, { 9, 2, "RA" }, { 10, 3, "RA" }, { 11, 4, "A" }, { 12, 5, "RA" },
        { 13, 6, "A" }, { 14, 7, "A" }, { 15, 0x80000000ul, "A" }, { 16, 0xFFFFFFFFul, "A" } };            // behind the last entry
    for (int k = 0; k < 10; ++k) {
        g_seq[0] = 0; g_bank[0] = g_bank[1] = 0; g_removed = 77; g_index = 77; g_data = 0;
        bank.Update(c[k].Type, c[k].Index, data);
        CHECK(std::strcmp(g_seq, c[k].Steps) == 0); CHECK(g_bank[1] == &bank && g_type == c[k].Type && g_index == c[k].Index && g_data == &data);
        CHECK(c[k].Steps[0] == 'R' ? g_bank[0] == &bank && g_removed == c[k].Index : g_removed == 77);
    }
    bank.GraphicList.First = bank.GraphicList.Last = 0;                      // an empty list
    g_seq[0] = 0; bank.Update(1, 0, data); CHECK(std::strcmp(g_seq, "A") == 0);
    if (g_bad) { std::printf("009fd910_TEST FAIL\n"); return 1; }
    std::printf("009fd910_TEST PASS\n");
    return 0;
}
