// Behaviour test for 0x0046C2D2 GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream&, vector<CObjectFamilyEntry>&): links the row's object.
// Checks the count, then Object as a long and Probability converted to a float for every entry, all on the one stream, in this order; the vector stays as it was.
#include <stdio.h>
#include <string.h>
class CObjectFamilyEntry { public: long Object; long Probability; };
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public: T* _M_start; T* _M_finish; T* _M_end_of_storage; };
}
class CDataOutputStream { public: void WriteSLONG(long); void WriteFloat(float); };
template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& entries);
template <> void __fastcall GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries);

struct SCall { const void* stream; char kind; long l; float f; };
static SCall g_calls[64]; static int g_n;
static void Note(const void* s, char kind, long l, float f) { if (g_n < 64) { g_calls[g_n].stream = s; g_calls[g_n].kind = kind; g_calls[g_n].l = l; g_calls[g_n].f = f; } ++g_n; }
void CDataOutputStream::WriteSLONG(long v) { Note(this, 'l', v, 0.0f); }
void CDataOutputStream::WriteFloat(float v) { Note(this, 'f', 0, v); }
#define CHECK(x) if (!(x)) { printf("FAIL count %d line %d\n", count, __LINE__); return 1; }

int main()
{
    static const long numbers[] = { 0, 1, -1, 7, 100, -2147483647L - 1, 16777217L, 2147483647L };
    CObjectFamilyEntry data[10], before[10]; char stream[4];
    for (int count = 0; count <= 9; ++count) {
        for (int i = 0; i < 10; ++i) { data[i].Object = 1000 + i * 37 + count; data[i].Probability = numbers[(i + count) & 7]; }
        memcpy(before, data, sizeof data);
        std::vector<CObjectFamilyEntry> v; v._M_start = data; v._M_finish = data + count; v._M_end_of_storage = data + 10;
        CDataOutputStream& s = *(CDataOutputStream*)stream; g_n = 0;
        GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(s, v);
        CHECK(g_n == 1 + 2 * count);
        CHECK(g_calls[0].kind == 'l' && g_calls[0].l == count && g_calls[0].stream == stream);
        for (int k = 0; k < count; ++k) {
            const SCall& a = g_calls[1 + 2 * k]; const SCall& b = g_calls[2 + 2 * k];
            CHECK(a.stream == stream && a.kind == 'l' && a.l == before[k].Object);
            float want = (float)before[k].Probability;
            CHECK(b.stream == stream && b.kind == 'f' && memcmp(&b.f, &want, 4) == 0);
        }
        CHECK(memcmp(before, data, sizeof data) == 0 && v._M_start == data && v._M_finish == data + count && v._M_end_of_storage == data + 10);
    }
    puts("PASS_0046c2d2_OK");
    return 0;
}
