// Behaviour test for 0x00440550 std::vector<float>::erase(float*, float*), linked with the row's object: the elements behind the range move down,
// the end follows, the first argument comes back; a range that reaches the end moves nothing.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* _M_start; T* _M_finish; T* _M_end_of_storage; T* erase(T* first, T* last); };
}
int main()
{
    float data[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    std::vector<float> v; v._M_start = data; v._M_finish = data + 7; v._M_end_of_storage = data + 8;
    CHECK(v.erase(data + 1, data + 3) == data + 1);
    CHECK(v._M_start == data && v._M_finish == data + 5 && v._M_end_of_storage == data + 8);
    CHECK(data[0] == 1 && data[1] == 4 && data[2] == 5 && data[3] == 6 && data[4] == 7 && data[7] == 8);
    CHECK(v.erase(data + 3, data + 5) == data + 3);                  // up to the end
    CHECK(v._M_finish == data + 3 && data[2] == 5 && data[3] == 6 && data[4] == 7);
    CHECK(v.erase(data + 1, data + 1) == data + 1);                  // an empty range
    CHECK(v._M_finish == data + 3 && data[0] == 1 && data[1] == 4 && data[2] == 5);
    CHECK(v.erase(data, data + 3) == data && v._M_finish == data);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00440550_TEST PASS\n");
    return 0;
}
