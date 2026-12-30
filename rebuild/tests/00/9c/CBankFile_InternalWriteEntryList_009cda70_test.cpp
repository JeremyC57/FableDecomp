// Behaviour test for 0x009CDA70 CBankFile::InternalWriteEntryList(CDataOutputStream&), linked with the row's object: the types that are written with their counts, one record for every entry that is valid, has data
// and needs no update, and the two sizes of the bank afterwards.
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

namespace std {
struct _Rb_tree_node_base { bool Red; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Red = false; root->Red = false; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
class CCharString { public: CCharString(const char* text, long length); CCharString(const CCharString& other); ~CCharString(); const char* Data; };
static int g_live = 0;                                                                                     // strings made and not yet destroyed
CCharString::CCharString(const char* text, long length) : Data(text) { if (length != -1) Word("length? "); ++g_live; }
CCharString::CCharString(const CCharString& other) : Data(other.Data) { ++g_live; }
CCharString::~CCharString() { --g_live; }
class CPackedUIntArray { public: unsigned long operator[](unsigned long index) const; };
static char g_bank[0x110], g_stream[4]; static long g_position;
unsigned long CPackedUIntArray::operator[](unsigned long index) const                                                                                                            // 0x00A629F0
{
    Word((char*)this == g_bank + 0x58 ? "" : "array? "); static const unsigned char types[3] = { 9, 8, 9 }; return types[index];
}
class CDataOutputStream { public: void WriteULONG(unsigned long value); void WritePresizedString(const CCharString& text); };
void CDataOutputStream::WriteULONG(unsigned long value) { if ((char*)this != g_stream) Word("stream? "); Number((long)value); Word(" "); g_position += 4; }                    // 0x00993EA0
void CDataOutputStream::WritePresizedString(const CCharString& text) { if ((char*)this != g_stream) Word("stream? "); Word(text.Data); Word(" "); g_position += 10; }          // 0x00995A80
static long __fastcall GetPosition(void* self) { return self == g_stream ? g_position : -1; }
static void __fastcall Write(void* self, int, const char* data, long size) { Word(self == g_stream ? "<" : "<?"); char b[2]; b[1] = 0; for (long i = 0; i < size; ++i) { b[0] = data[i]; Word(b); } Word("> "); g_position += size; }
class CBankFile { protected: unsigned long InternalWriteEntryList(CDataOutputStream& stream); };
extern "C" unsigned long __fastcall WriteList(void* bank, int, void* stream);
#pragma comment(linker, "/alternatename:@WriteList@12=?InternalWriteEntryList@CBankFile@@QAEKAAVCDataOutputStream@@@Z")
struct SRuntime { unsigned long Offset, Size; unsigned char Type; bool Valid; };
struct SUpdate { unsigned long Crc, InfoSize; const char* Info; const char** Names; long NameCount; bool RequiresUpdate; };

int main()
{
    static SRuntime runtime[6] = { { 16, 20, 5, true }, { 300, 9, 7, false }, { 0, 9, 7, true }, { 400, 9, 7, true }, { 200, 50, 5, true }, { 40, 4, 2, true } };
    static const char* names[2] = { "one.big", "two.big" }; static const char* symbols[6] = { "S0", "S1", "S2", "S3", "S4", "S5" };
    static SUpdate update[6] = { { 1000, 3, "abc", names, 2, false }, { 1001, 1, "x", names, 1, false }, { 1002, 1, "x", names, 1, false }, { 1003, 1, "x", names, 1, true }, { 1004, 1, "z", names, 0, false }, { 1005, 2, "yy", names, 1, false } };
    static void* updates[6]; static unsigned long sums[6] = { 90, 91, 92, 93, 94, 95 }; static void* table[8]; int i;
    for (i = 0; i < 8; ++i) table[i] = (void*)UnusedSlot; table[2] = (void*)GetPosition; table[4] = (void*)Write; Put(g_stream, 0, (void*)table);
    for (i = 0; i < 6; ++i) updates[i] = &update[i];
    Put(g_bank, 0x20, runtime); Put(g_bank, 0x24, runtime + 6); Put(g_bank, 0x2c, (void*)updates); Put(g_bank, 0x30, (void*)(updates + 6)); Put(g_bank, 0x14, sums); Put(g_bank, 0x18, sums + 6);
    Put(g_bank, 8, symbols); Put(g_bank, 0x0c, symbols + 6); Put(g_bank, 0xa8, 5000L); g_position = 100;
    CHECK(WriteList(g_bank, 0, g_stream) == 3);                                                                // entries 0, 4 and 5: 1 is not valid, 2 has no data, 3 is to be updated
    CHECK(strcmp(g_words, "2 2 1 5 2 "
        "42 0 5 20 16 1000 S0 90 2 one.big two.big 3 <abc> "
        "42 4 5 50 200 1004 S4 94 0 1 <z> "
        "42 5 2 4 40 1005 S5 95 1 one.big 2 <yy> ") == 0);
    CHECK(g_live == 0 && AT(long, g_bank, 0xa4) == g_position - 250 && AT(long, g_bank, 0xa8) == 5000);         // counted from the end of the last data; the file is already longer
    // the types from the packed array, a bank without names, the stream behind all data
    Put(g_bank, 0x5c, 1L); Put(g_bank, 0x0c, symbols); Put(g_bank, 0x24, runtime + 1); Put(g_bank, 0x30, (void*)(updates + 1)); runtime[0].Offset = 16;
    for (i = 0; i < 2; ++i) runtime[i] = runtime[4 + i]; updates[0] = &update[1]; updates[1] = &update[5]; Put(g_bank, 0x30, (void*)(updates + 2)); update[1].RequiresUpdate = true;
    g_words[0] = 0; g_position = 7000;
    CHECK(WriteList(g_bank, 0, g_stream) == 1);
    CHECK(strcmp(g_words, "1 9 1 42 1 9 4 40 1005 (Unknown) 91 1 one.big 2 <yy> ") == 0 && g_live == 0);
    CHECK(AT(long, g_bank, 0xa4) == g_position - 7000 && AT(long, g_bank, 0xa8) == g_position && AT(unsigned long, g_bank, 0x5c) == 1);
    puts("009cda70_TEST PASS");
    return 0;
}
