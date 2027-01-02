// Behaviour test for 0x00A243B0 CMeshDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data), run on the object of the row.
// An index inside MeshesAndAnimations (+0x380) with an entry: the entry's Reset (slot 3), then the bank's InitialiseEntry (slot 21); every other index, and an
// empty place: NotifyEntryAdded (slot 12) alone. The three arguments arrive unchanged. The function is reached through slot 13, its place in table 0x0129CE94.
#include <cstdio>
#include <cstring>

template <class T> class CArray { public: T* First; T* Last; T* End; };
static char g_seq[32]; static int g_bad = 0;
static void Step(const char* s) { if (std::strlen(g_seq) < 24) std::strcat(g_seq, s); }

static const void* g_entry = 0;
class CMeshDataBankEntry { public:
    virtual void v0() { Step("?"); } virtual void v1() { Step("?"); } virtual void v2() { Step("?"); }
    virtual void Reset() { Step("r"); g_entry = this; }                       // slot 3
    virtual void v4() { Step("?"); }
};
#define WRONG(n) virtual void v##n() { Step("?"); }
static const void* g_bank = 0; static unsigned long g_type = 0, g_index = 0; static const void* g_data = 0;
class CMeshDataBank { public:
    WRONG(0) WRONG(1) WRONG(2) WRONG(3) WRONG(4) WRONG(5) WRONG(6) WRONG(7) WRONG(8) WRONG(9) WRONG(10) WRONG(11)
protected:
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);      // slot 12
    virtual void NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data);    // slot 13, the row
public:
    WRONG(14) WRONG(15) WRONG(16) WRONG(17) WRONG(18) WRONG(19) WRONG(20)
protected:
    virtual void InitialiseEntry(unsigned long type, unsigned long index, const CArray<char>& data);       // slot 21
public:
    WRONG(22)
    unsigned char Before[0x37C];
    CArray<CMeshDataBankEntry*> MeshesAndAnimations;                         // +0x380
    void Update(unsigned long t, unsigned long i, const CArray<char>& d) { NotifyEntryUpdated(t, i, d); }
};
static void Arguments(const void* bank, unsigned long t, unsigned long i, const void* d) { g_bank = bank; g_type = t; g_index = i; g_data = d; }
void CMeshDataBank::NotifyEntryAdded(unsigned long t, unsigned long i, const CArray<char>& d) { Step("A"); Arguments(this, t, i, &d); }
void CMeshDataBank::InitialiseEntry(unsigned long t, unsigned long i, const CArray<char>& d) { Step("I"); Arguments(this, t, i, &d); }

#define CHECK(c) do { if (!(c)) { std::printf("line %d: %s\n", __LINE__, #c); g_bad = 1; } } while (0)
int main()
{
    static CMeshDataBank bank; static CMeshDataBankEntry a, b; CMeshDataBankEntry* list[6] = { &a, 0, &b, 0, &a, &a }; static CArray<char> data;
    CHECK((char*)&bank.MeshesAndAnimations - (char*)&bank == 0x380);
    bank.MeshesAndAnimations.First = list; bank.MeshesAndAnimations.Last = list + 4; bank.MeshesAndAnimations.End = list + 6;
    struct { unsigned long Type, Index; const char* Steps; const void* Entry; } c[] = {
        { 7, 0, "rI", &a }, { 8, 2, "rI", &b }, { 9, 1, "A", 0 }, { 10, 3, "A", 0 },   // an entry twice, an empty place twice
        { 11, 4, "A", 0 }, { 12, 5, "A", 0 }, { 13, 0x80000000ul, "A", 0 }, { 14, 0xFFFFFFFFul, "A", 0 } };   // behind the last entry
    for (int i = 0; i < 8; ++i) {
        g_seq[0] = 0; g_entry = 0; Arguments(0, 0, 77, 0);
        bank.Update(c[i].Type, c[i].Index, data);
        CHECK(std::strcmp(g_seq, c[i].Steps) == 0); CHECK(g_entry == c[i].Entry);
        CHECK(g_bank == &bank && g_type == c[i].Type && g_index == c[i].Index && g_data == &data);
    }
    bank.MeshesAndAnimations.First = bank.MeshesAndAnimations.Last = 0;      // an empty list
    g_seq[0] = 0; bank.Update(1, 0, data); CHECK(std::strcmp(g_seq, "A") == 0);
    if (g_bad) { std::printf("00a243b0_TEST FAIL\n"); return 1; }
    std::printf("00a243b0_TEST PASS\n");
    return 0;
}
