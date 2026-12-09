// 009c8c00 behaviour test: NGameText::CDataBank::NotifyEntryAdded(datatype, index, info_buffer) on host stand-ins. Only while the
// bank file is read-only: the entry table grows with null entries until it covers `index`; datatype 0 appends a text entry whose
// narrator index is the buffer's first long and points the entry at it; datatype 1 appends a group entry and points the entry at it;
// datatype 2 reads a count then that many null-terminated narrator names into Narrators; then the base notification gets the same
// arguments. Not read-only: nothing at all (not even the base call). Expected results by hand. C++03.
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)
struct Entry { int Kind; };
struct TextEntry : Entry { void* PText; long NarratorIndex; TextEntry(long n) : PText(0), NarratorIndex(n) { Kind = 0; } };
struct GroupEntry : Entry { void* PGroup; GroupEntry() : PGroup(0) { Kind = 1; } };
struct Stream {                                   // stand-in for CMemoryDataInputStream over the info buffer
    const char* P; const char* E;
    Stream(const char* p, unsigned long n) : P(p), E(p + n) {}
    unsigned long ReadULONG() { unsigned long v = 0; if (E - P >= 4) { memcpy(&v, P, 4); P += 4; } return v; }
    std::string ReadNullTerminatedString() { std::string s; while (P < E && *P) s += *P++; if (P < E) ++P; return s; }
};
struct Bank {
    bool ReadOnly; int BaseCalls; unsigned long BaseType, BaseIndex; const std::vector<char>* BaseInfo;
    std::vector<Entry*> Entries; std::vector<TextEntry> TextEntryBuffer; std::vector<GroupEntry> GroupEntryBuffer;
    std::vector<std::string> Narrators;
    Bank() : ReadOnly(true), BaseCalls(0), BaseType(0), BaseIndex(0), BaseInfo(0) { TextEntryBuffer.reserve(8); GroupEntryBuffer.reserve(8); }
    void BaseNotifyEntryAdded(unsigned long t, unsigned long i, const std::vector<char>& d) { ++BaseCalls; BaseType = t; BaseIndex = i; BaseInfo = &d; }
    static const char* GetAsCArray(const std::vector<char>& d) { return d.size() ? &d[0] : (const char*)&d; }
    void NotifyEntryAdded(unsigned long datatype, unsigned long index, const std::vector<char>& info_buffer) {
        if (ReadOnly) {
            while (index >= Entries.size())
                Entries.push_back(0);
            if (datatype == 0) {
                long narrator_index; memcpy(&narrator_index, GetAsCArray(info_buffer), 4);
                TextEntryBuffer.push_back(TextEntry(narrator_index));
                Entries[index] = &TextEntryBuffer.back();
            } else if (datatype == 1) {
                GroupEntryBuffer.push_back(GroupEntry());
                Entries[index] = &GroupEntryBuffer.back();
            } else if (datatype == 2) {
                Stream info_stream(GetAsCArray(info_buffer), (unsigned long)info_buffer.size());
                unsigned long narrator_count = info_stream.ReadULONG();
                Narrators.resize(narrator_count);
                for (unsigned long c1 = 0; c1 < narrator_count; ++c1)
                    Narrators[c1] = info_stream.ReadNullTerminatedString();
            }
            BaseNotifyEntryAdded(datatype, index, info_buffer);
        }
    }
};
static std::vector<char> Long(long v) { std::vector<char> d(4); memcpy(&d[0], &v, 4); return d; }
int main()
{
    Bank b;
    std::vector<char> t7 = Long(7);
    b.NotifyEntryAdded(0, 2, t7);                 // table grows to 3 (two nulls), entry 2 -> text entry, narrator 7
    CHECK(b.Entries.size() == 3 && b.Entries[0] == 0 && b.Entries[1] == 0);
    CHECK(b.TextEntryBuffer.size() == 1 && b.TextEntryBuffer[0].NarratorIndex == 7 && b.TextEntryBuffer[0].PText == 0);
    CHECK(b.Entries[2] == &b.TextEntryBuffer[0]);
    CHECK(b.BaseCalls == 1 && b.BaseType == 0 && b.BaseIndex == 2 && b.BaseInfo == &t7);
    std::vector<char> none;
    b.NotifyEntryAdded(1, 1, none);               // no growth; entry 1 -> group entry
    CHECK(b.Entries.size() == 3 && b.GroupEntryBuffer.size() == 1 && b.Entries[1] == &b.GroupEntryBuffer[0]);
    CHECK(b.Entries[1]->Kind == 1 && b.TextEntryBuffer.size() == 1);
    CHECK(b.BaseCalls == 2 && b.BaseType == 1 && b.BaseIndex == 1);
    std::vector<char> names = Long(3);
    const char raw[] = "Hero\0Guard\0Bandit";
    names.insert(names.end(), raw, raw + sizeof(raw));
    b.NotifyEntryAdded(2, 4, names);              // grows to 5 with nulls (entry 4 stays null), reads three names
    CHECK(b.Entries.size() == 5 && b.Entries[3] == 0 && b.Entries[4] == 0);
    CHECK(b.Narrators.size() == 3);
    if (b.Narrators.size() == 3) { CHECK(b.Narrators[0] == "Hero"); CHECK(b.Narrators[1] == "Guard"); CHECK(b.Narrators[2] == "Bandit"); }
    CHECK(b.BaseCalls == 3 && b.BaseType == 2 && b.BaseIndex == 4);
    b.NotifyEntryAdded(9, 5, none);               // unknown type: only growth + base call
    CHECK(b.Entries.size() == 6 && b.Entries[5] == 0 && b.BaseCalls == 4 && b.BaseType == 9);
    b.ReadOnly = false;
    b.NotifyEntryAdded(0, 20, t7);                // not read-only: nothing, not even the base notification
    CHECK(b.Entries.size() == 6 && b.TextEntryBuffer.size() == 1 && b.BaseCalls == 4);
    if (g_fail) { printf("009c8c00_TEST FAIL\n"); return 1; }
    printf("009c8c00_TEST PASS\n");
    return 0;
}