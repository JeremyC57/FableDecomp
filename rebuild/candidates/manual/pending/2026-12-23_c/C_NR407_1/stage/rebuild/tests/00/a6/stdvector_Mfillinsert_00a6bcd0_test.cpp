// Behaviour test for 0x00A6BCD0 std::vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert, linked with the row's object: n copies of the pointer
// go in at the position, the tail moves up, and every reference is counted; without room the call goes on to _M_insert_overflow, which stands here.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Object { void** table; long refs; int deletes; };
static void __fastcall Delete(Object* self) { ++self->deletes; }
static void* g_slots[2] = { 0, (void*)Delete };
class CManagedTextureData;
template <class T> class CIVCountedPointer { public: Object* p; };
typedef CIVCountedPointer<CManagedTextureData> TPointer;
namespace std {
template <class T> class allocator;
struct __false_type { };
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    void _M_fill_insert(T* position, unsigned int n, const T& value);
protected:
    void _M_insert_overflow(T* position, const T& value, const __false_type& tag, unsigned int n, bool atEnd);
};
}
static int g_overflows = 0; static const void *g_this = 0, *g_position = 0, *g_value = 0; static unsigned int g_n = 0; static bool g_atEnd = true;
namespace std {
template <class T, class A> void vector<T, A>::_M_insert_overflow(T* position, const T& value, const __false_type&, unsigned int n, bool atEnd)
{
    ++g_overflows; g_this = this; g_position = position; g_value = &value; g_n = n; g_atEnd = atEnd;
}
template void vector<TPointer>::_M_insert_overflow(TPointer*, const TPointer&, const __false_type&, unsigned int, bool);    // 0x00A6BA60
}
static Object g_o[7];                  // six objects of the vector, the last one is the value
static Object g_guard;                 // stands before the first element: a copy of it would delete it
static TPointer g_block[20], *g_data = g_block + 4; static std::vector<TPointer> g_v; static TPointer g_x;
static void Build(int size, int capacity)
{
    int i;
    for (i = 0; i < 7; ++i) { g_o[i].table = g_slots; g_o[i].refs = i < size || i == 6 ? 1 : 0; g_o[i].deletes = 0; }
    for (i = 0; i < 16; ++i) g_data[i].p = i < size ? &g_o[i] : 0;
    g_guard.table = g_slots; g_guard.refs = g_guard.deletes = 0;
    for (i = 0; i < 4; ++i) g_block[i].p = &g_guard;
    g_x.p = &g_o[6]; g_v._M_start = g_data; g_v._M_finish = g_data + size; g_v._M_end_of_storage = g_data + capacity;
}
static void After(int size, int at, int n)
{
    int i;
    CHECK(g_v._M_start == g_data && g_v._M_finish == g_data + size + n);
    for (i = 0; i < size + n; ++i) CHECK(g_data[i].p == (i < at ? &g_o[i] : i < at + n ? &g_o[6] : &g_o[i - n]));
    CHECK(g_data[size + n].p == 0 && g_guard.refs == 0 && g_guard.deletes == 0);
    for (i = 0; i < 7; ++i) CHECK(g_o[i].refs == (i == 6 ? 1 + n : i < size ? 1 : 0) && g_o[i].deletes == 0);
}
int main()
{
    Build(5, 9); g_v._M_fill_insert(g_data + 1, 2, g_x); After(5, 1, 2);       // the tail is longer than n
    Build(5, 9); g_v._M_fill_insert(g_data + 3, 4, g_x); After(5, 3, 4);       // the tail is shorter than n; the room is just enough
    Build(5, 9); g_v._M_fill_insert(g_data + 3, 2, g_x); After(5, 3, 2);       // the tail is as long as n
    Build(5, 9); g_v._M_fill_insert(g_data + 5, 3, g_x); After(5, 5, 3);       // at the end
    Build(5, 9); g_v._M_fill_insert(g_data + 1, 0, g_x); After(5, 1, 0);       // no element
    Build(2, 9); g_v._M_fill_insert(g_data + 1, 5, g_x); After(2, 1, 5);       // n is larger than the vector
    CHECK(g_overflows == 0);
    Build(5, 7); g_v._M_fill_insert(g_data + 2, 3, g_x); After(5, 2, 0);       // no room
    CHECK(g_overflows == 1 && g_this == &g_v && g_position == g_data + 2 && g_value == &g_x && g_n == 3 && !g_atEnd);
    Build(4, 9); g_x.p = 0; g_v._M_fill_insert(g_data + 1, 1, g_x);            // a null pointer as value
    CHECK(g_data[1].p == 0 && g_data[2].p == &g_o[1] && g_data[4].p == &g_o[3] && g_o[1].refs == 1 && g_o[3].refs == 1 && g_o[6].refs == 1);
    Build(3, 9); g_x.p = &g_o[6]; g_o[6].refs = 0; g_v._M_fill_insert(g_data + 3, 0, g_x);
    CHECK(g_o[6].deletes == 0 && g_overflows == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a6bcd0_TEST PASS\n");
    return 0;
}
